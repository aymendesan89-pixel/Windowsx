package com.windowsx.ps3mirror;

import android.app.Activity;
import android.os.Bundle;
import android.view.Gravity;
import android.widget.Button;
import android.widget.EditText;
import android.widget.ImageView;
import android.widget.LinearLayout;
import android.widget.TextView;
import java.net.InetSocketAddress;
import java.net.Socket;

public class MainActivity extends Activity {
    private EditText host;
    private TextView status;
    private ImageView screen;
    private Thread testThread;

    @Override public void onCreate(Bundle state) {
        super.onCreate(state);
        LinearLayout root = new LinearLayout(this);
        root.setOrientation(LinearLayout.VERTICAL);
        root.setPadding(20, 28, 20, 20);
        root.setBackgroundColor(0xFF101820);

        TextView title = new TextView(this);
        title.setText("WINDOWS X • PS3 REMOTE PLAY");
        title.setTextColor(0xFFFFFFFF);
        title.setTextSize(21);
        title.setGravity(Gravity.CENTER);
        root.addView(title);

        host = new EditText(this);
        host.setSingleLine(true);
        host.setInputType( android.text.InputType.TYPE_CLASS_TEXT);
        host.setHint("PS3 IP address");
        host.setTextColor(0xFFFFFFFF);
        host.setHintTextColor(0xFF9AA8B5);
        root.addView(host);

        Button test = new Button(this);
        test.setText("TEST PS3 REMOTE PLAY CONNECTION");
        root.addView(test);

        status = new TextView(this);
        status.setTextColor(0xFFFFFFFF);
        status.setText("Enter the PS3 IP address. Connect both devices to the same Wi-Fi network.");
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

        test.setOnClickListener(v -> testRemotePlayPort());
    }

    private void testRemotePlayPort() {
        final String ip = host.getText().toString().trim();
        if (ip.isEmpty() || ip.contains(" ") || ip.contains("/")) {
            status.setText("Enter a valid PS3 IP address.");
            return;
        }
        if (testThread != null) testThread.interrupt();
        status.setText("Checking the PS3 Remote Play service on TCP port 9293...");
        testThread = new Thread(() -> {
            try (Socket socket = new Socket()) {
                socket.connect(new InetSocketAddress(ip, 9293), 4000);
                runOnUiThread(() -> status.setText(
                        "TCP port 9293 is reachable on " + ip
                        + ". This confirms network access only; registration, PREMO authentication, "
                        + "and video decoding are not implemented yet."));
            } catch (Exception e) {
                String reason = e instanceof java.net.SocketTimeoutException
                        ? "Connection timed out"
                        : (e.getMessage() == null ? "Connection failed" : e.getMessage());
                final String message = reason;
                runOnUiThread(() -> status.setText(
                        "Could not reach PS3 Remote Play on TCP 9293: " + message
                        + ". Check the IP, same Wi-Fi, and that Remote Play is enabled."));
            }
        }, "ps3-remote-play-port-test");
        testThread.start();
    }

    @Override protected void onDestroy() {
        if (testThread != null) testThread.interrupt();
        super.onDestroy();
    }
}
