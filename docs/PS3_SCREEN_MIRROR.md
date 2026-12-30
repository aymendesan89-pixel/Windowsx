# PS3 Screen Mirror

This feature is being added to the existing WINDOWS X PS3 homebrew project.

## Intended user flow

1. Open **PS3 Screen Mirror** from the WINDOWS X Start menu.
2. The PS3 displays a six-digit pairing code.
3. Enter the PS3 IP address and code in the Android companion app.
4. The PS3 checks the code over the local network.

## Implemented so far

- Added the PS3 menu entry and six-digit code display.
- Added a PS3-side TCP/HTTP listener on port **8765** using the PSL1GHT networking library.
- Added `POST /pair` validation against the code currently displayed by WINDOWS X.
- Added explicit `403` for an incorrect code.
- Added `GET /stream.mjpg` response with HTTP `503` while no real frame source exists.
- Added the Android companion and an automated GitHub Actions APK build.

## Current limitations

Pairing is a real network handshake once the PS3 build is installed and the console is connected to the same LAN. It is not yet a video mirror: the stream endpoint deliberately returns HTTP 503 because no valid frame source is connected.

The existing WINDOWS X renderer owns its own RSX framebuffers. Reading those buffers can mirror the WINDOWS X application itself, but it does not automatically capture the PS3 XMB or other games. Capturing the whole console output would require a separate system-level capture approach and must be validated on the target firmware. Do not claim full-console mirroring until that is proven.

The current six-digit code is a prototype token. Expiration, secure random generation, and rotation after pairing still need hardening before public release.

## Next milestones

1. Confirm the PS3 network server compiles and starts on target hardware.
2. Test pairing from an Android phone on the same local network.
3. Decide and validate a technically viable video source. A separate HDMI capture path may be blocked by HDCP; this must be tested before promising XMB/game capture.
4. Implement bounded, low-latency frame transport only after the source is proven.
