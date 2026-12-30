# Android companion — PS3 Screen Mirror

The first Android receiver scaffold is in `android/`.

## Current client protocol draft

- Pairing: `POST http://PS3_IP:8765/pair`
- JSON body: `{"code":"123456"}`
- Expected success: HTTP 200
- Video: `GET http://PS3_IP:8765/stream.mjpg`
- Video body: concatenated JPEG frames (MJPEG-style)

The Android app provides the IP/code form and sends the pairing request. The PS3 desktop code now starts a TCP/HTTP pairing listener on port 8765 and validates the six-digit code at `POST /pair`. A successful pairing response is HTTP 200; an incorrect code is rejected. The `GET /stream.mjpg` endpoint currently returns HTTP 503 because a video-frame source has not been implemented. The Android app reports this as a successful pairing followed by an unavailable video source.

## Full-screen capture status

The receiver cannot itself capture PS3 output. The PS3 must supply frames. Capturing XMB and game output from software running on the PS3 is not established by this scaffold. A capture device on the external video path is a separate possible architecture; HDMI HDCP can prevent ordinary HDMI capture, so a compatible capture path must be tested before promising full-screen support.

## Build

Open the `android/` directory in Android Studio and build the `app` module. A Gradle wrapper is not included yet.
