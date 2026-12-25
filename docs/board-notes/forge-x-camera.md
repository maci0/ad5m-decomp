# forge-x camera: `mjpg_streamer` MJPEG passthrough

Verified on `kunos`. Companion to [forge-x-boot-architecture.md](forge-x-boot-architecture.md).

## Architecture and source
- `mjpg_streamer` forwards native UVC MJPEG frames (`U0AS01A-0`, `ab20:1276`) 1:1 from `input_uvc.so` to `output_http.so` (`multipart/x-mixed-replace`) without transcoding. The T113-S3 has no hardware H.264 encoder ([Cedar VE investigation](https://github.com/maci0/reforge/blob/main/docs/research/ui-camera/2026-06-04-cedar-ve-encode-and-camera-fw.md), [`lab/venc-vendor/FINDINGS.md`](https://github.com/maci0/reforge/blob/main/lab/venc-vendor/FINDINGS.md)), so passthrough avoids software x264.
- Project: <https://github.com/DrA1ex/ff5m> (`S98camera`, `docs/CAMERA.md`); MJPG-streamer v2.0 (`jacksonliam/mjpg-streamer-experimental`, patched by ff5m with a `-fs` frame-size cap and `-b 1`).
- Paths: `/opt/bin/mjpg_streamer`, `/opt/lib/mjpg-streamer/{input_uvc,output_http}.so`, `/opt/mjpg-streamer/www`.

## Service and endpoints (`:8080`)
`/opt/config/mod/.shell/S98camera {start|stop|restart|reload}` is skipped under `SKIP_MOD*` and runs only when `camera=1` in `/opt/config/mod_data/variables.cfg` (default `0`; enable with `SET_MOD PARAM='camera' VALUE=1`). It sets the v4l2 format, applies `E_*` effects if `POST_PROCESSING=1`, and starts through `start-stop-daemon` (PID `/run/camera.pid`):

```
mjpg_streamer \
  -o "/opt/lib/mjpg-streamer/output_http.so -w /opt/mjpg-streamer/www -p 8080" \
  -i "/opt/lib/mjpg-streamer/input_uvc.so -d /dev/video0 -r ${WIDTH}x${HEIGHT} -f ${FPS} -b 1 [-fs W*H*2]"
```

- `http://<printer>:8080/?action=stream`: MJPEG stream (`multipart/x-mixed-replace`)
- `http://<printer>:8080/?action=snapshot`: single JPEG frame
- `http://<printer>:8080/control.htm`: page with the v4l2 controls

## Config (`/opt/config/mod_data/camera.conf`)
The default is `/opt/config/mod/.cfg/default/camera.conf`. Apply changes with `S98camera restart` (or `reload`); they persist across reboots.

| Key | Meaning |
|---|---|
| `WIDTH` / `HEIGHT` | v4l2 MJPG size: 640×480, 1280×720, 1280×960, 1440×1080, 1920×1080 |
| `FPS` | per-resolution FPS (720p: 30/20/15/10/7.5/5) |
| `VIDEO` | `auto` or `videoN` |
| `REDUCE_MEMORY` | `1` adds `-fs W*H*2`; `0` = uncapped |
| `POST_PROCESSING` / `E_*` | `1` applies v4l2 brightness/contrast/gain/gamma/hue/saturation/sharpness/exposure |

## 720p30 setting (2026-06-04 on `kunos`)
The unit was set to `WIDTH=1280`, `HEIGHT=720`, `FPS=30` with `camera=1` (previous config backed up to `camera.conf.bak720`), and `:8080` was verified serving ~183 KB/frame. 720p frames are ~3–4× larger than 480p (~150–200 KB). If RAM runs short during prints on 128 MB, set `REDUCE_MEMORY=1` or drop to 720p@15 / 480p.
