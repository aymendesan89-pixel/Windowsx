# PS3 to Android live display: capture hardware path

## Why the current network stream cannot show the PS3 screen

The PS3 application can expose pairing and network control endpoints, but an ordinary PS3 homebrew application cannot read the complete HDMI output produced by the XMB, games, or other applications. The current `/stream.mjpg` endpoint therefore returns HTTP 503 intentionally. Do not treat pairing success as video capture success.

## Practical full-screen capture architecture

For displaying the actual PS3 output on an Android phone, use an external HDMI-to-USB UVC capture device:

```text
PS3 HDMI OUT
    |
    v
HDMI capture device (UVC)
    |
    v
USB OTG adapter
    |
    v
Android phone running Windows X
```

The Android app must then discover the USB capture device, request USB permission, open its video interface, and render incoming frames. Camera2 external-camera support varies by Android manufacturer and device; a dedicated UVC implementation may be required.

## Important compatibility checks

1. Confirm the phone supports USB OTG and can power the capture device.
2. Confirm the capture device is UVC-compatible and advertises a supported video format/resolution.
3. Check whether the phone exposes the device through Android's external Camera2 API. If not, the app needs a USB/UVC library and native USB video handling.
4. PS3 HDMI output may be protected by HDCP. Many capture devices will show a black screen or refuse capture when HDCP is active. Do not assume that a generic capture dongle bypasses HDCP.
5. Test with a permitted, unprotected HDMI source first, then test the PS3. Do not promise compatibility until the exact phone and capture device are tested.

## Current software status

- PS3 pairing endpoint: implemented.
- Android IP + six-digit pairing UI: implemented.
- Network MJPEG endpoint: placeholder only; returns HTTP 503.
- Android USB/UVC capture input: not implemented yet.
- Full PS3 XMB/game mirroring: not available from the current software build.

## Next development task

Implement an Android capture-input screen that checks for an attached USB video device and reports whether Android exposes it as an external camera. Keep the existing network pairing screen separate; pairing is not a substitute for the HDMI video path. After device discovery works on the target phone, add preview and frame rendering, then test resolution, rotation, latency, and disconnect/reconnect behavior.
