# PS3 Screen Mirror

This feature is being added to the existing WINDOWS X PS3 homebrew project.

## Intended user flow

1. Open **PS3 Screen Mirror** from the WINDOWS X Start menu.
2. The PS3 displays a six-digit pairing code.
3. Enter that code in the Android companion app.
4. After a verified local-network pairing, the phone displays a live, silent video stream.

## Current implementation stage

- Added a PS3 menu entry and a six-digit pairing-code display.
- The current code is a local UI preview only. It does **not** establish a network connection and does **not** stream video yet.
- The Android companion, authenticated pairing handshake, frame capture/encoding, and network transport remain to be implemented.

## Important capture limitation

The existing WINDOWS X renderer owns its own RSX framebuffers. Reading those buffers can mirror the WINDOWS X application itself, but it does not automatically capture the PS3 XMB or other games. Capturing the whole console output would require a separate system-level capture approach and must be validated on the target firmware; this project must not claim full-console mirroring until that is proven.

## Planned transport

Use a short-lived pairing token on the PS3, bind the phone to the same local network, and stream downscaled image frames without audio or remote-control input. Pairing codes must expire and be replaced after a successful pairing or timeout.
