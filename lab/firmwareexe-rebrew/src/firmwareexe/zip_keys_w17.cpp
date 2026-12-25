// ZipImpl minizip-style crypt.h key functions (static linkage, -O0)
// Matches firmwareExe 0x0027c18c, 0x0027c1c0, 0x0027c254

#define CRC32(c, b) ((*(pcrc_32_tab + (((int)(c) ^ (b)) & 0xff))) ^ ((c) >> 8))

// ADDRESS: FIRMWAREEXE 0x0027c18c
// SYMBOL: _ZL12decrypt_bytePmPKj
static int decrypt_byte(unsigned long *pkeys, const unsigned int *pcrc_32_tab)
{
    unsigned temp;
    (void)pcrc_32_tab;
    temp = ((unsigned)(*(pkeys + 2)) & 0xffff) | 2;
    return (int)(((temp * (temp ^ 1)) >> 8) & 0xff);
}

// ADDRESS: FIRMWAREEXE 0x0027c1c0
// SYMBOL: _ZL11update_keysPmPKji
static int update_keys(unsigned long *pkeys, const unsigned int *pcrc_32_tab, int c)
{
    (*(pkeys + 0)) = CRC32((*(pkeys + 0)), c);
    (*(pkeys + 1)) += (*(pkeys + 0)) & 0xff;
    (*(pkeys + 1)) = (*(pkeys + 1)) * 134775813L + 1;
    {
        register int keyshift = (int)((*(pkeys + 1)) >> 24);
        (*(pkeys + 2)) = CRC32((*(pkeys + 2)), keyshift);
    }
    return c;
}

// ADDRESS: FIRMWAREEXE 0x0027c254
// SYMBOL: _ZL9init_keysPKcPmPKj
static void init_keys(const char *passwd, unsigned long *pkeys, const unsigned int *pcrc_32_tab)
{
    *(pkeys + 0) = 305419896L;
    *(pkeys + 1) = 591751049L;
    *(pkeys + 2) = 878082192L;
    while (*passwd != '\0') {
        update_keys(pkeys, pcrc_32_tab, (int)*passwd);
        passwd++;
    }
}

// Keep static functions emitted when compiling standalone
void _zip_keys_w17_keep(const char *p, unsigned long *k, const unsigned int *t)
{
    init_keys(p, k, t);
    (void)decrypt_byte(k, t);
}
