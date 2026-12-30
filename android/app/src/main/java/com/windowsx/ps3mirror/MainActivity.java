package com.windowsx.ps3mirror;

import android.app.Activity;
import android.os.Bundle;
import android.view.Gravity;
import android.widget.Button;
import android.widget.EditText;
import android.widget.ImageView;
import android.widget.LinearLayout;
import android.widget.TextView;
import java.net.DatagramPacket;
import java.net.DatagramSocket;
import java.net.InetAddress;
import java.nio.charset.StandardCharsets;
import java.util.Locale;

public class MainActivity extends Activity {
    private EditText host;
    private TextView status;
    private ImageView screen;
    private Thread discoveryThread;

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
        host.setHint("PS3 IP address (or find automatically)");
        host.setTextColor(0xFFFFFFFF);
        host.setHintTextColor(0xFF9AA8B5);
        root.addView(host);

        Button discover = new Button(this);
        discover.setText("FIND PS3 ON WI-FI");
        root.addView(discover);

        status = new TextView(this);
        status.setTextColor(0xFFFFFFFF);
        status.setText("Connect the phone and PS3 to the same Wi-Fi network, then search.");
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

        discover.setOnClickListener(v -> discoverPs3());
    }

    private void discoverPs3() {
        if (discoveryThread != null && discoveryThread.isAlive()) {
            discoveryThread.interrupt();
        }
        status.setText("Searching for PS3 Remote Play on the local network...");
        discoveryThread = new Thread(() -> {
            try (DatagramSocket socket = new DatagramSocket()) {
                socket.setBroadcast(true);
                socket.setSoTimeout(3500);
                byte[] request = new byte[] {'S', 'R', 'C', 'H'};
                DatagramPacket search = new DatagramPacket(
                        request, request.length,
                        InetAddress.getByName("255.255.255.255"), 9293);
                socket.send(search);

                long deadline = System.currentTimeMillis() + 3500;
                byte[] buffer = new byte[512];
                while (!Thread.currentThread().isInterrupted()
                        && System.currentTimeMillis() < deadline) {
                    DatagramPacket response = new DatagramPacket(buffer, buffer.length);
                    try {
                        socket.receive(response);
                    } catch (java.net.SocketTimeoutException timeout) {
                        break;
                    }
                    if (response.getLength() < 16) continue;
                    byte[] data = response.getData();
                    if (data[0] != 'R' || data[1] != 'E'
                            || data[2] != 'S' || data[3] != 'P') continue;

                    String ip = response.getAddress().getHostAddress();
                    StringBuilder mac = new StringBuilder();
                    for (int i = 10; i < 16; i++) {
                        if (i > 10) mac.append(':');
                        mac.append(String.format(Locale.US, "%02X", data[i] & 0xFF));
                    }
                    String nickname = "";
                    if (response.getLength() > 16) {
                        int length = Math.min(128, response.getLength() - 16);
                        int textLength = 0;
                        while (textLength < length && data[16 + textLength] != 0) textLength++;
                        nickname = new String(data, 16, textLength, StandardCharsets.US_ASCII).trim();
                    }
                    final String foundIp = ip;
                    final String foundName = nickname;
                    final String foundMac = mac.toString();
                    runOnUiThread(() -> {
                        host.setText(foundIp);
                        String label = foundName.isEmpty() ? "PS3" : foundName;
                        status.setText("PS3 found: " + label + "\\nIP: " + foundIp
                                + "\\nMAC: " + foundMac
                                + "\\nDiscovery succeeded. Native video session is the next stage.");
                    });
                    return;
                }
                runOnUiThread(() -> status.setText(
                        "No PS3 discovery response. Check same Wi-Fi and that Remote Play is enabled. "
                        + "This test only searches; it does not start video yet."));
            } catch (Exception e) {
                final String message = e.getMessage() == null ? "Network error" : e.getMessage();
                runOnUiThread(() -> status.setText("Discovery error: " + message));
            }
        }, "ps3-remote-play-discovery");
        discoveryThread.start();
    }

    @Override protected void onDestroy() {
        if (discoveryThread != null) discoveryThread.interrupt();
        super.onDestroy();
    }
}
