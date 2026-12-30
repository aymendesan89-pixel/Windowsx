# Native PS3 Remote Play for Windows X (Android)

## Goal

Show the PS3 Remote Play picture on an Android phone over the local network, with no HDMI capture card, USB accessory, PC, or other external device.

The intended first milestone is the PS3 XMB. Game support must be tested per title: PS3 Remote Play does not guarantee that every game can be streamed.

## Important correction to the current prototype

The current Windows X mirror service on TCP port 8765 is a custom pairing server. It is not the Sony PREMO Remote Play protocol and cannot obtain the PS3 XMB or game frames. Its `/stream.mjpg` endpoint intentionally returns HTTP 503. The six-digit code in that prototype is unrelated to the PS3's native Remote Play registration PIN.

Do not extend the custom MJPEG server as if it were the native streaming path. Keep it isolated as a diagnostic prototype until the native client is implemented.

## Native protocol direction

Use the PS3 PREMO / Remote Play protocol as the implementation target. Public references include:

- Open Remote Play (open-rp), an earlier open-source implementation of the PS3 Remote Play protocol: https://github.com/dsokoloski/open-rp
- PS3 Remote Play protocol notes and supported media modes: https://playstationdev.wiki/ps3/Remote_Play
- PS3 Remote Play for iOS, which describes a PREMO client architecture and references Open Remote Play: https://github.com/Cruyfford/PS3-RemotePlay-iOS

These references are research inputs, not proof that an Android port will work on every PS3 firmware or every title.

## Verified research findings and constraints

- Open Remote Play documents TCP/UDP port 9293 and requires Remote Play registration material.
- Its documented setup imports an `export.orp` file produced by its PSP exporter, plus a `keys.orp` file. Therefore, simply entering the PC registration PIN is not enough for that implementation.
- The PSP exporter workflow is not suitable for this user's no-extra-device requirement. A separate Android-side registration/credential path must be researched before implementing authentication.
- The iOS PS3 client project documents an alternative experimental path on HEN/CFW: obtain the PS3 registry file over the console's own FTP service, extract Remote Play credentials, then import them into the client. The registry contains sensitive console/network data and must never be uploaded to logs or GitHub. This approach is experimental and must be handled locally on the phone with explicit user confirmation.
- A TCP connection test to port 9293 only checks reachability. It does not authenticate, register, or prove that video is available.

## Android implementation milestones

1. **Protocol research and licensing**
   - Inspect the open-rp implementation and its license.
   - Identify the exact registration, authentication, session, transport, and media-decoding steps needed for a clean Android implementation.
   - Do not copy code until license compatibility is checked.

2. **Registration and credentials**
   - Implement the supported PS3 Remote Play registration flow.
   - Store any required registration material securely on Android.
   - Never log or display private registration keys.
   - Do not treat the Windows X six-digit prototype code as a Sony registration PIN.

3. **Session connection**
   - Implement PREMO discovery/session setup and authentication.
   - Report precise connection stages and protocol errors in the app.
   - Validate against the user's PS3 on the same LAN before claiming success.

4. **Video decoding and display**
   - Implement the negotiated PS3 video codec and packet handling.
   - Decode frames on Android and display them in the existing screen view.
   - Add frame timing, resolution, disconnect, and reconnect handling.

5. **Compatibility testing**
   - First verify XMB streaming.
   - Then test individual Remote Play-capable games.
   - Clearly report unsupported titles rather than claiming universal game support.

## Current status

- Android IP and six-digit custom pairing UI: prototype only.
- PS3 custom HTTP pairing endpoint: prototype only.
- Native PREMO registration/session client: not implemented.
- Native video transport/decoder: not implemented.
- Full-screen PS3 Remote Play on Android: not yet achieved.

## Acceptance criteria

A milestone is complete only after a real PS3 responds to the native protocol and Android displays actual frames from the console. A successful custom HTTP pairing response is not evidence of video streaming.
