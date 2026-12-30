# Android companion — PS3 Screen Mirror

The first Android receiver scaffold is in `android/`.

## Current client protocol draft

- Pairing: `POST http://PS3_IP:8765/pair`
- JSON body: `{"code":"123456"}`
- Expected success: HTTP 200
- Video: `GET http://PS3_IP:8765/stream.mjpg`
- Video body: concatenated JPEG frames (MJPEG-style)

The app currently provides the IP/code form and attempts the above requests. It does not yet connect to a working PS3 service because the PS3-side network server and frame source are not implemented.

## Full-screen capture status

The receiver cannot itself capture PS3 output. The PS3 must supply frames. Capturing XMB and game output from software running on the PS3 is not established by this scaffold. A capture device on the external video path is a separate possible architecture; HDMI HDCP can prevent ordinary HDMI capture, so a compatible capture path must be tested before promising full-screen support.

## Build

Open the `android/` directory in Android Studio and build the `app` module. A Gradle wrapper is not included yet.
