package com.windowsx.ps3mirror;

import android.app.Activity;
import android.os.Bundle;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.view.Gravity;
import android.widget.Button;
import android.widget.EditText;
import android.widget.ImageView;
import android.widget.LinearLayout;
import android.widget.TextView;
import java.io.BufferedInputStream;
import java.io.ByteArrayOutputStream;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.HttpURLConnection;
import java.net.URL;
import java.nio.charset.StandardCharsets;

public class MainActivity extends Activity {
    private EditText host, code;
    private TextView status;
    private ImageView screen;
    private volatile boolean running = false;
    private Thread streamThread;

    @Override public void onCreate(Bundle state) {
        super.onCreate(state);
        LinearLayout root = new LinearLayout(this);
        root.setOrientation(LinearLayout.VERTICAL);
        root.setPadding(20, 28, 20, 20);
        root.setBackgroundColor(0xFF101820);

        TextView title = new TextView(this);
        title.setText("PS3 SCREEN MIRROR");
        title.setTextColor(0xFFFFFFFF);
        title.setTextSize(23);
        title.setGravity(Gravity.CENTER);
        root.addView(title);

        host = new EditText(this);
        host.setSingleLine(true);
        host.setHint("PS3 IP address (example: 192.168.1.20)");
        host.setTextColor(0xFFFFFFFF);
        host.setHintTextColor(0xFF9AA8B5);
        root.addView(host);

        code = new EditText(this);
        code.setSingleLine(true);
        code.setInputType(2);
        code.setHint("6-digit pairing code");
        code.setTextColor(0xFFFFFFFF);
        code.setHintTextColor(0xFF9AA8B5);
        root.addView(code);

        Button connect = new Button(this);
        connect.setText("PAIR AND VIEW");
        root.addView(connect);

        status = new TextView(this);
        status.setTextColor(0xFFFFFFFF);
        status.setText("Enter the PS3 address and pairing code.");
        root.addView(status);

        screen = new ImageView(this);
        screen.setBackgroundColor(0xFF000000);
        screen.setAdjustViewBounds(true);
        screen.setScaleType(ImageView.ScaleType.FIT_CENTER);
        LinearLayout.LayoutParams imageParams = new LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT, 0, 1);
        imageParams.topMargin = 18;
        root.addView(screen, imageParams);
        setContentView(root);

        connect.setOnClickListener(v -> startPairing());
    }

    private void startPairing() {
        final String ip = host.getText().toString().trim();
        final String pin = code.getText().toString().trim();
        if (ip.isEmpty() || !pin.matches("[0-9]{6}")) {
            status.setText("Enter a PS3 IP address and a 6-digit code.");
            return;
        }
        stopStream();
        status.setText("Connecting to PS3...");
        running = true;
        streamThread = new Thread(() -> {
            HttpURLConnection pair = null;
            try {
                URL pairUrl = new URL("http://" + ip + ":8765/pair");
                pair = (HttpURLConnection) pairUrl.openConnection();
                pair.setRequestMethod("POST");
                pair.setConnectTimeout(5000);
                pair.setReadTimeout(5000);
                pair.setDoOutput(true);
                pair.setRequestProperty("Content-Type", "application/json");
                byte[] body = ("{\"code\":\"" + pin + "\"}").getBytes(StandardCharsets.UTF_8);
                pair.setFixedLengthStreamingMode(body.length);
                try (OutputStream out = pair.getOutputStream()) { out.write(body); }
                int result = pair.getResponseCode();
                if (result != 200) throw new Exception("Pairing rejected (HTTP " + result + ")");
                runOnUiThread(() -> status.setText("Paired. Waiting for video stream..."));
            } catch (Exception e) {
                running = false;
                final String msg = e.getMessage();
                runOnUiThread(() -> status.setText("Connection unavailable: " + msg));
                if (pair != null) pair.disconnect();
                return;
            } finally {
                if (pair != null) pair.disconnect();
            }

            HttpURLConnection stream = null;
            try {
                stream = (HttpURLConnection) new URL("http://" + ip + ":8765/stream.mjpg").openConnection();
                stream.setConnectTimeout(5000);
                stream.setReadTimeout(15000);
                int streamCode = stream.getResponseCode();
                if (streamCode != 200) {
                    if (streamCode == 503) {
                        throw new Exception("Paired successfully, but the PS3 has no video-frame source yet (HTTP 503).");
                    }
                    throw new Exception("Stream request failed (HTTP " + streamCode + ").");
                }
                try (InputStream in = new BufferedInputStream(stream.getInputStream())) {
                    while (running) {
                        Bitmap frame = readJpeg(in);
                        if (frame == null) break;
                        runOnUiThread(() -> screen.setImageBitmap(frame));
                    }
                }
            } catch (Exception e) {
                final String msg = e.getMessage();
                runOnUiThread(() -> status.setText("No live stream: " + msg));
            } finally {
                running = false;
                if (stream != null) stream.disconnect();
            }
        }, "ps3-mirror-stream");
        streamThread.start();
    }

    // Reads concatenated JPEG frames (SOI ... EOI); suitable for the planned MJPEG endpoint.
    private Bitmap readJpeg(InputStream in) throws Exception {
        ByteArrayOutputStream bytes = new ByteArrayOutputStream(256 * 1024);
        int previous = -1;
        boolean started = false;
        while (running) {
            int current = in.read();
            if (current < 0) return null;
            if (!started) {
                if (previous == 0xFF && current == 0xD8) {
                    bytes.write(0xFF); bytes.write(0xD8); started = true;
                }
            } else {
                bytes.write(current);
                if (previous == 0xFF && current == 0xD9) {
                    byte[] data = bytes.toByteArray();
                    return BitmapFactory.decodeByteArray(data, 0, data.length);
                }
                if (bytes.size() > 4 * 1024 * 1024) throw new Exception("Frame too large");
            }
            previous = current;
        }
        return null;
    }

    private void stopStream() {
        running = false;
        if (streamThread != null) streamThread.interrupt();
    }

    @Override protected void onDestroy() {
        stopStream();
        super.onDestroy();
    }
}
