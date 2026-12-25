/*
 * eboard_iap.c - Clean-room drop-in 64-KiB IAP bootloader for AD5M Eboard (N32G455)
 *
 * Wire-compatible with IAPCommand, boot_eboard_mcu, flash_iap.py, and Eboard-20231012.hex
 * (@ 0x08010000). Verified against factory ARMCC 5 SWD dump (sha256 f5bb9056..., 9,356 B
 * active; 0x08002800..0x0800FFFF wafer-test remnant). See docs/board-notes/eboard-iap-bootloader.md.
 *
 * Protocol (USART1 PA9/PA10 @ 115200 8E1, WL=9-bit):
 *   - Warm-reset bypass: if BKP_DAT1 (0x40006C04) == 0x1234 and app valid, clear & boot 0x08010000.
 *   - Resident loop: emits "Ready.\r\n" every ~500 ms.
 *   - 'A' (0x41): ACK (0x06) + boot valid app @ 0x08010000.
 *   - 'C' (0x43): ACK + receive 1,030-B XMODEM-1K frames ([0]=SOH 0x01, [1]=seq, [2..3]=len LE,
 *     [4..1027]=data, [1028..1029]=CRC-16-CCITT LE poly 0x1021/init 0) -> ACK or NAK (0x15).
 *   - EOT (0x04): lock flash, ACK, wait for 'A' -> ACK -> boot.
 *
 * License: MIT
 */

#include <stdint.h>

/* Memory map (N32G455, 512 KiB Flash) */
#define IAP_FLASH_BASE      0x08000000UL
#define APP_FLASH_BASE      0x08010000UL
#define APP_FLASH_END       0x08080000UL
#define FLASH_PAGE_SIZE     0x00000800UL /* 2 KiB per page */

#define SRAM_BASE           0x20000000UL
#define SRAM_END            0x20020000UL /* valid initial SP: SRAM_BASE < SP <= SRAM_END */

#define BKP_MAGIC_SKIP_IAP  0x1234U

/* Wire protocol constants (115200 8E1) */
#define PROTO_SOH           0x01U
#define PROTO_EOT           0x04U
#define PROTO_ACK           0x06U
#define PROTO_NAK           0x15U
#define PROTO_CMD_BOOT      0x41U /* 'A' */
#define PROTO_CMD_SYNC      0x43U /* 'C' */

#define FRAME_DATA_SIZE     1024U
#define FRAME_BODY_SIZE     (1U + 2U + FRAME_DATA_SIZE + 2U) /* 1029 B after SOH */

/* Hardware registers (N32G45x User Manual / n32g45x_regs.h) */
#define SCB_VTOR            (*(volatile uint32_t *)0xE000ED08UL)
#define SYST_CSR            (*(volatile uint32_t *)0xE000E010UL)
#define SYST_RVR            (*(volatile uint32_t *)0xE000E014UL)
#define SYST_CVR            (*(volatile uint32_t *)0xE000E018UL)

#define RCC_APB2PCLKEN      (*(volatile uint32_t *)0x40021018UL)
#define RCC_APB1PCLKEN      (*(volatile uint32_t *)0x4002101CUL)

#define PWR_CTRL            (*(volatile uint32_t *)0x40007000UL)
#define BKP_DAT1            (*(volatile uint16_t *)0x40006C04UL)

#define GPIOA_PH_CFG        (*(volatile uint32_t *)0x40010804UL)
#define GPIOA_POD           (*(volatile uint32_t *)0x4001080CUL)

#define USART1_STS          (*(volatile uint16_t *)0x40013800UL)
#define USART1_DAT          (*(volatile uint16_t *)0x40013804UL)
#define USART1_BRCF         (*(volatile uint16_t *)0x40013808UL)
#define USART1_CTRL1        (*(volatile uint16_t *)0x4001380CUL)
#define USART1_CTRL2        (*(volatile uint16_t *)0x40013810UL)
#define USART1_CTRL3        (*(volatile uint16_t *)0x40013814UL)

#define FLASH_KEY           (*(volatile uint32_t *)0x40022004UL)
#define FLASH_STS           (*(volatile uint32_t *)0x4002200CUL)
#define FLASH_CTRL          (*(volatile uint32_t *)0x40022010UL)
#define FLASH_ADD           (*(volatile uint32_t *)0x40022014UL)

#define USART_STS_RXDNE     (1U << 5)
#define USART_STS_TXC       (1U << 6)
#define USART_STS_TXDE      (1U << 7)

#define FLASH_STS_BUSY      0x00000001UL
#define FLASH_STS_ERR_MASK  0x0000005CUL /* PG | PV | WRP | EV */
#define FLASH_STS_CLR_MASK  0x0000007CUL

#define FLASH_CTRL_PG       0x00000001UL
#define FLASH_CTRL_PER      0x00000002UL
#define FLASH_CTRL_START    0x00000040UL
#define FLASH_CTRL_LOCK     0x00000080UL

/* HSI = 8 MHz default after reset: 1 ms = 8,000 ticks */
#define HSI_HZ              8000000UL
#define TICKS_PER_MS        (HSI_HZ / 1000UL)

/* Linker symbols */
extern uint32_t _estack;
extern uint32_t _sidata, _sdata, _edata, _sbss, _ebss;

void Reset_Handler(void);
static void Default_Handler(void);

/* Minimal Cortex-M4F vector table (16 core exceptions) */
__attribute__((section(".isr_vector"), used))
const uint32_t g_pfnVectors[16] = {
    (uint32_t)&_estack,
    (uint32_t)Reset_Handler,
    (uint32_t)Default_Handler, /* NMI */
    (uint32_t)Default_Handler, /* HardFault */
    (uint32_t)Default_Handler, /* MemManage */
    (uint32_t)Default_Handler, /* BusFault */
    (uint32_t)Default_Handler, /* UsageFault */
    0, 0, 0, 0,
    (uint32_t)Default_Handler, /* SVCall */
    (uint32_t)Default_Handler, /* DebugMon */
    0,
    (uint32_t)Default_Handler, /* PendSV */
    (uint32_t)Default_Handler  /* SysTick */
};

static void Default_Handler(void) {
    for (;;) {
        __asm__ volatile("nop");
    }
}

/* SysTick @ 8 MHz HSI (polled 1 ms counter) */
static void systick_init(void) {
    SYST_CSR = 0;
    SYST_RVR = TICKS_PER_MS - 1UL;
    SYST_CVR = 0;
    SYST_CSR = 0x05UL; /* ENABLE | CLKSOURCE=HCLK */
}

static uint32_t g_ms_ticks;

static void systick_poll(void) {
    if (SYST_CSR & (1UL << 16)) {
        g_ms_ticks++;
    }
}

/* USART1 (PA9 TX / PA10 RX @ 115200 8E1 on 8 MHz HSI) */
static void usart1_init(void) {
    /* Enable AFIO (bit 0), GPIOA (bit 2), USART1 (bit 14) on APB2 */
    RCC_APB2PCLKEN |= (1UL << 0) | (1UL << 2) | (1UL << 14);

    /* PA9 = AF Push-Pull 50 MHz (0xB), PA10 = Input Pull-Up (0x8) */
    uint32_t ph = GPIOA_PH_CFG;
    ph &= ~(0xFFUL << 4);
    ph |= (0x8BUL << 4);
    GPIOA_PH_CFG = ph;
    GPIOA_POD |= (1UL << 10); /* Pull-up on RX (PA10) */

    /* 8,000,000 / (16*115,200) = 4.3403 -> mantissa 4, frac 5 -> BRR 0x0045 */
    USART1_CTRL1 = 0;
    USART1_CTRL2 = 0;
    USART1_CTRL3 = 0;
    USART1_BRCF = 0x0045U;
    /* UE (13) | WL=9bit (12) | PCEN (10, even parity PSEL=0) | TXEN (3) | RXEN (2) */
    USART1_CTRL1 = (uint16_t)((1U << 13) | (1U << 12) | (1U << 10) | (1U << 3) | (1U << 2));
}

static void usart1_tx_byte(uint8_t b) {
    while ((USART1_STS & USART_STS_TXDE) == 0U) {
        systick_poll();
    }
    USART1_DAT = b;
}

static void usart1_tx_flush(void) {
    while ((USART1_STS & USART_STS_TXC) == 0U) {
        systick_poll();
    }
}

static void usart1_tx_str(const char *s) {
    while (*s) {
        usart1_tx_byte((uint8_t)*s++);
    }
}

static int usart1_rx_byte_timeout(uint8_t *out, uint32_t timeout_ms) {
    uint32_t start = g_ms_ticks;
    for (;;) {
        if (USART1_STS & USART_STS_RXDNE) {
            *out = (uint8_t)(USART1_DAT & 0xFFU);
            return 1;
        }
        systick_poll();
        if ((uint32_t)(g_ms_ticks - start) >= timeout_ms) {
            return 0;
        }
    }
}

/* CRC-16-CCITT / XMODEM (poly 0x1021, init 0x0000) */
static uint16_t crc16_ccitt(const uint8_t *data, uint32_t len) {
    uint16_t crc = 0x0000U;
    for (uint32_t i = 0; i < len; i++) {
        crc ^= (uint16_t)((uint16_t)data[i] << 8);
        for (int b = 0; b < 8; b++) {
            if (crc & 0x8000U) {
                crc = (uint16_t)((crc << 1) ^ 0x1021U);
            } else {
                crc = (uint16_t)(crc << 1);
            }
        }
    }
    return crc;
}

/* N32G455 internal flash programming (app region >= 0x08010000 only) */
static void flash_unlock(void) {
    FLASH_KEY = 0x45670123UL;
    FLASH_KEY = 0xCDEF89ABUL;
}

static void flash_lock(void) {
    FLASH_CTRL |= FLASH_CTRL_LOCK;
}

static int flash_wait_ready(uint32_t timeout) {
    while ((FLASH_STS & FLASH_STS_BUSY) != 0UL) {
        systick_poll();
        if (timeout-- == 0UL) {
            return 0;
        }
    }
    return (FLASH_STS & FLASH_STS_ERR_MASK) == 0UL;
}

static int flash_erase_page(uint32_t page_addr) {
    if (page_addr < APP_FLASH_BASE || page_addr >= APP_FLASH_END) {
        return 0; /* Never erase the 64-KiB IAP slot */
    }
    FLASH_STS |= FLASH_STS_CLR_MASK;
    if (!flash_wait_ready(0x000B0000UL)) {
        return 0;
    }
    FLASH_CTRL |= FLASH_CTRL_PER;
    FLASH_ADD = page_addr;
    FLASH_CTRL |= FLASH_CTRL_START;
    int ok = flash_wait_ready(0x000B0000UL);
    FLASH_CTRL &= ~FLASH_CTRL_PER;
    return ok;
}

static int flash_program_word(uint32_t addr, uint32_t word) {
    if (addr < APP_FLASH_BASE || addr >= APP_FLASH_END || (addr & 3UL) != 0UL) {
        return 0;
    }
    FLASH_STS |= FLASH_STS_CLR_MASK;
    if (!flash_wait_ready(0x00002000UL)) {
        return 0;
    }
    FLASH_CTRL |= FLASH_CTRL_PG;
    *(volatile uint32_t *)addr = word;
    int ok = flash_wait_ready(0x00002000UL);
    FLASH_CTRL &= ~FLASH_CTRL_PG;
    return ok && (*(volatile uint32_t *)addr == word);
}

/* Application validation & jump (0x08010000) */
static int app_is_valid(void) {
    uint32_t sp = *(volatile uint32_t *)(APP_FLASH_BASE + 0UL);
    uint32_t rv = *(volatile uint32_t *)(APP_FLASH_BASE + 4UL);
    if (sp <= SRAM_BASE || sp > SRAM_END || (sp & 3UL) != 0UL) {
        return 0;
    }
    if ((rv & 1UL) == 0UL || rv < APP_FLASH_BASE || rv >= APP_FLASH_END) {
        return 0;
    }
    return 1;
}

static void jump_to_app(void) {
    uint32_t sp = *(volatile uint32_t *)(APP_FLASH_BASE + 0UL);
    uint32_t rv = *(volatile uint32_t *)(APP_FLASH_BASE + 4UL);

    /* Leave peripherals & SysTick quiet before handing off to application */
    __asm__ volatile("cpsid i" ::: "memory");
    SYST_CSR = 0;
    USART1_CTRL1 = 0;
    SCB_VTOR = APP_FLASH_BASE;
    __asm__ volatile("dsb sy\n\tisb sy" ::: "memory");

    __asm__ volatile(
        "msr msp, %0\n\t"
        "bx  %1\n\t"
        :
        : "r"(sp), "r"(rv)
        : "memory");
    for (;;) {
    }
}

/* Backup domain check (BKP_DAT1 == 0x1234 warm-reset bypass) */
static int check_and_clear_bkp_bypass(void) {
    RCC_APB1PCLKEN |= (1UL << 28) | (1UL << 27); /* PWREN | BKPEN */
    PWR_CTRL |= (1UL << 8);                      /* DBKP write enable */
    if (BKP_DAT1 == BKP_MAGIC_SKIP_IAP) {
        BKP_DAT1 = 0U;
        return 1;
    }
    return 0;
}

/* IAP download state machine (1,030-B XMODEM-1K frames) */
static uint8_t g_frame_buf[FRAME_BODY_SIZE];

static void run_iap_download(void) {
    uint32_t write_addr = APP_FLASH_BASE;
    uint32_t erased_up_to = APP_FLASH_BASE;
    uint32_t frame_count = 0;
    uint8_t expected_seq = 0;

    for (;;) {
        uint8_t cmd = 0;
        if (!usart1_rx_byte_timeout(&cmd, 10000UL)) {
            /* 10 s idle timeout: return to "Ready.\r\n" resident loop */
            return;
        }

        if (cmd == PROTO_CMD_SYNC && frame_count == 0U) {
            usart1_tx_byte(PROTO_ACK);
            continue;
        }

        if (cmd == PROTO_CMD_BOOT && frame_count == 0U) {
            if (app_is_valid()) {
                usart1_tx_byte(PROTO_ACK);
                usart1_tx_flush();
                jump_to_app();
            }
            continue;
        }

        if (cmd == PROTO_EOT) {
            flash_lock();
            usart1_tx_byte(PROTO_ACK);
            /* Wait for host 'A' (0x41) to boot the newly flashed app */
            uint8_t post = 0;
            if (usart1_rx_byte_timeout(&post, 3000UL) && post == PROTO_CMD_BOOT) {
                if (app_is_valid()) {
                    usart1_tx_byte(PROTO_ACK);
                    usart1_tx_flush();
                    jump_to_app();
                }
            }
            return;
        }

        if (cmd != PROTO_SOH) {
            continue;
        }

        /* Receive remaining 1,029 bytes: seq(1) + len(2) + data(1024) + crc(2) */
        int rx_ok = 1;
        for (uint32_t i = 0; i < FRAME_BODY_SIZE; i++) {
            if (!usart1_rx_byte_timeout(&g_frame_buf[i], 1000UL)) {
                rx_ok = 0;
                break;
            }
        }
        if (!rx_ok) {
            usart1_tx_byte(PROTO_NAK);
            continue;
        }

        uint16_t valid_len = (uint16_t)g_frame_buf[1] | ((uint16_t)g_frame_buf[2] << 8);
        const uint8_t *payload = &g_frame_buf[3];
        uint16_t rx_crc = (uint16_t)g_frame_buf[3 + FRAME_DATA_SIZE] |
                          ((uint16_t)g_frame_buf[4 + FRAME_DATA_SIZE] << 8);

        if (valid_len == 0U || valid_len > FRAME_DATA_SIZE ||
            g_frame_buf[0] != expected_seq ||
            write_addr + FRAME_DATA_SIZE > APP_FLASH_END) {
            usart1_tx_byte(PROTO_NAK);
            continue;
        }

        if (crc16_ccitt(payload, FRAME_DATA_SIZE) != rx_crc) {
            usart1_tx_byte(PROTO_NAK);
            continue;
        }

        /* Erase any 2-KiB pages needed for this 1-KiB block and program words */
        flash_unlock();
        int prog_ok = 1;
        while (erased_up_to < write_addr + FRAME_DATA_SIZE) {
            if (!flash_erase_page(erased_up_to)) {
                prog_ok = 0;
                break;
            }
            erased_up_to += FLASH_PAGE_SIZE;
        }
        if (prog_ok) {
            /* Program only valid_len bytes (0xFF-pad final word); ignore untrusted wire padding. */
            for (uint32_t off = 0; off < valid_len; off += 4U) {
                uint32_t word = 0xFFFFFFFFUL;
                if (off < valid_len) {
                    word = (word & 0xFFFFFF00UL) | (uint32_t)payload[off];
                }
                if (off + 1U < valid_len) {
                    word = (word & 0xFFFF00FFUL) | ((uint32_t)payload[off + 1U] << 8);
                }
                if (off + 2U < valid_len) {
                    word = (word & 0xFF00FFFFUL) | ((uint32_t)payload[off + 2U] << 16);
                }
                if (off + 3U < valid_len) {
                    word = (word & 0x00FFFFFFUL) | ((uint32_t)payload[off + 3U] << 24);
                }
                if (!flash_program_word(write_addr + off, word)) {
                    prog_ok = 0;
                    /* Force page re-erase on retry (flash bits only clear 1->0). */
                    erased_up_to = write_addr;
                    break;
                }
            }
        }
        flash_lock();

        if (!prog_ok) {
            usart1_tx_byte(PROTO_NAK);
            continue;
        }

        write_addr += FRAME_DATA_SIZE;
        frame_count++;
        expected_seq = (uint8_t)(expected_seq + 1U);
        usart1_tx_byte(PROTO_ACK);
    }
}

/* Entry point */
void Reset_Handler(void) {
    /* Copy .data and zero .bss */
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;
    while (dst < &_edata) {
        *dst++ = *src++;
    }
    for (dst = &_sbss; dst < &_ebss; dst++) {
        *dst = 0;
    }

    SCB_VTOR = IAP_FLASH_BASE;

    /* Warm-reset bypass: Klipper FIRMWARE_RESTART writes 0x1234 to BKP_DAT1 */
    if (check_and_clear_bkp_bypass() && app_is_valid()) {
        jump_to_app();
    }

    systick_init();
    usart1_init();

    /* Resident loop: emit "Ready.\r\n" every 500 ms until 'A' or 'C' arrives */
    for (;;) {
        usart1_tx_str("Ready.\r\n");
        uint32_t start = g_ms_ticks;
        while ((uint32_t)(g_ms_ticks - start) < 500UL) {
            if (USART1_STS & USART_STS_RXDNE) {
                uint8_t ch = (uint8_t)(USART1_DAT & 0xFFU);
                if (ch == PROTO_CMD_BOOT && app_is_valid()) {
                    usart1_tx_byte(PROTO_ACK);
                    usart1_tx_flush();
                    jump_to_app();
                } else if (ch == PROTO_CMD_SYNC) {
                    usart1_tx_byte(PROTO_ACK);
                    run_iap_download();
                    break;
                }
            }
            systick_poll();
        }
    }
}
