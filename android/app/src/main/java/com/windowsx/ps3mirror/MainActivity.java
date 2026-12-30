package com.windowsx.ps3mirror;

import android.app.Activity;
import android.graphics.Bitmap;
import android.os.Handler;
import android.os.Looper;
import android.os.Bundle;
import android.text.InputType;
import android.view.Gravity;
import android.widget.Button;
import android.widget.EditText;
import android.widget.ImageView;
import android.widget.LinearLayout;
import android.widget.TextView;
import java.io.BufferedInputStream;
import java.io.BufferedReader;
import java.io.BufferedWriter;
import java.io.ByteArrayOutputStream;
import java.io.File;
import java.io.FileOutputStream;
import java.io.InputStreamReader;
import java.io.OutputStreamWriter;
import java.net.InetSocketAddress;
import java.net.Socket;
import java.nio.charset.StandardCharsets;
import java.nio.ByteBuffer;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

public class MainActivity extends Activity {
    private EditText host, ftpUser, ftpPassword, registrationCode;
    private TextView status;
    private ImageView screen;
    private Thread worker;
    private final Handler frameHandler = new Handler(Looper.getMainLooper());
    private final byte[] frameBytes = new byte[1920 * 1088 * 4];
    private final int[] frameSize = new int[2];
    private Bitmap frameBitmap;
    private boolean framePolling;

    private native boolean nativeStart(String host, String nickname, byte[] mac, byte[] id, byte[] key);
    private native String nativeStatus();
    private native boolean nativeGetFrame(byte[] target, int[] dimensions);
    private native void nativeStop();

    static { System.loadLibrary("premo"); }

    @Override public void onCreate(Bundle state) {
        super.onCreate(state);
        LinearLayout root = new LinearLayout(this);
        root.setOrientation(LinearLayout.VERTICAL);
        root.setPadding(20, 24, 20, 16);
        root.setBackgroundColor(0xFF101820);

        TextView title = new TextView(this);
        title.setText("WINDOWS X • PS3 REMOTE PLAY");
        title.setTextColor(0xFFFFFFFF);
        title.setTextSize(21);
        title.setGravity(Gravity.CENTER);
        root.addView(title);

        host = field("PS3 IP address", InputType.TYPE_CLASS_TEXT);
        root.addView(host);

        TextView pairingTitle = new TextView(this);
        pairingTitle.setText("PS3 DEVICE REGISTRATION");
        pairingTitle.setTextColor(0xFF64D8CB);
        pairingTitle.setTextSize(16);
        pairingTitle.setPadding(0, 12, 0, 2);
        root.addView(pairingTitle);

        registrationCode = field("8-digit registration code", InputType.TYPE_CLASS_NUMBER);
        registrationCode.setFilters(new android.text.InputFilter[] {
                new android.text.InputFilter.LengthFilter(8)
        });
        root.addView(registrationCode);

        Button verifyCode = new Button(this);
        verifyCode.setText("CHECK REGISTRATION CODE");
        root.addView(verifyCode);
        verifyCode.setOnClickListener(v -> checkRegistrationCode());

        Button test = new Button(this);
        test.setText("TEST REMOTE PLAY PORT 9293");
        root.addView(test);
        test.setOnClickListener(v -> testRemotePlayPort());

        TextView ftpTitle = new TextView(this);
        ftpTitle.setText("READ-ONLY REGISTRATION BACKUP");
        ftpTitle.setTextColor(0xFF64D8CB);
        ftpTitle.setTextSize(16);
        ftpTitle.setPadding(0, 12, 0, 2);
        root.addView(ftpTitle);

        ftpUser = field("FTP username", InputType.TYPE_CLASS_TEXT);
        root.addView(ftpUser);
        ftpPassword = field("FTP password (not saved)", InputType.TYPE_CLASS_TEXT | InputType.TYPE_TEXT_VARIATION_PASSWORD);
        root.addView(ftpPassword);

        Button backup = new Button(this);
        backup.setText("DOWNLOAD xRegistry.sys (READ ONLY)");
        root.addView(backup);
        backup.setOnClickListener(v -> downloadRegistry());

        Button connect = new Button(this);
        connect.setText("START PREMO REMOTE PLAY");
        root.addView(connect);
        connect.setOnClickListener(v -> startPremo());

        Button stop = new Button(this);
        stop.setText("STOP REMOTE PLAY");
        root.addView(stop);
        stop.setOnClickListener(v -> {
            try { stopFramePolling(); nativeStop(); screen.setImageBitmap(null); setStatus("Remote Play stopped."); }
            catch (Throwable e) { setStatus("Could not stop PREMO: " + e.getClass().getSimpleName()); }
        });

        status = new TextView(this);
        status.setTextColor(0xFFFFFFFF);
        status.setText("Connect the PS3 and phone to the same local network. Enable the PS3 FTP server first.");
        status.setPadding(0, 8, 0, 8);
        root.addView(status);

        screen = new ImageView(this);
        screen.setBackgroundColor(0xFF000000);
        screen.setAdjustViewBounds(true);
        screen.setScaleType(ImageView.ScaleType.FIT_CENTER);
        LinearLayout.LayoutParams imageParams = new LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT, 0, 1);
        imageParams.topMargin = 8;
        root.addView(screen, imageParams);
        setContentView(root);
    }

    private EditText field(String hint, int type) {
        EditText e = new EditText(this);
        e.setSingleLine(true);
        e.setInputType(type);
        e.setHint(hint);
        e.setTextColor(0xFFFFFFFF);
        e.setHintTextColor(0xFF9AA8B5);
        return e;
    }

    private void setStatus(String message) {
        runOnUiThread(() -> status.setText(message));
    }

    private void startWorker(Runnable task, String name) {
        if (worker != null) worker.interrupt();
        worker = new Thread(task, name);
        worker.start();
    }

    private void startPremo() {
        final String ip = host.getText().toString().trim();
        if (ip.isEmpty() || ip.contains(" ") || ip.contains("/")) {
            setStatus("Enter a valid PS3 IP address.");
            return;
        }
        startWorker(() -> {
            try {
                PremoCredentials.Data c = PremoCredentials.load(getFilesDir());
                boolean started = nativeStart(ip, c.nickname, c.mac, c.id, c.key);
                java.util.Arrays.fill(c.mac, (byte) 0);
                java.util.Arrays.fill(c.id, (byte) 0);
                java.util.Arrays.fill(c.key, (byte) 0);
                if (!started) throw new Exception("PREMO could not start. Check PS3 Remote Play standby and registration.");
                runOnUiThread(() -> { setStatus("PREMO client started. Waiting for the PS3 session and first video frame..."); startFramePolling(); });
            } catch (Throwable e) {
                setStatus("PREMO start failed: " + safeMessage(e instanceof Exception ? (Exception)e : new Exception(e)));
            }
        }, "premo-start");
    }

    private void startFramePolling() {
        framePolling = true;
        frameHandler.removeCallbacks(frameTask);
        frameHandler.post(frameTask);
    }

    private void stopFramePolling() {
        framePolling = false;
        frameHandler.removeCallbacks(frameTask);
    }

    private final Runnable frameTask = new Runnable() {
        @Override public void run() {
            if (!framePolling || isFinishing()) return;
            try {
                if (nativeGetFrame(frameBytes, frameSize)) {
                    int w = frameSize[0], h = frameSize[1];
                    if (w > 0 && h > 0 && (long) w * h * 4 <= frameBytes.length) {
                        if (frameBitmap == null || frameBitmap.getWidth() != w || frameBitmap.getHeight() != h) {
                            frameBitmap = Bitmap.createBitmap(w, h, Bitmap.Config.ARGB_8888);
                        }
                        frameBitmap.copyPixelsFromBuffer(ByteBuffer.wrap(frameBytes, 0, w * h * 4));
                        screen.setImageBitmap(frameBitmap);
                        status.setText("PS3 video is being displayed (" + w + " × " + h + ").");
                    }
                } else {
                    String message = nativeStatus();
                    if (message != null && !message.isEmpty()) status.setText(message);
                }
            } catch (Throwable e) {
                status.setText("Video decode/display error: " + e.getClass().getSimpleName());
            }
            if (framePolling) frameHandler.postDelayed(this, 33);
        }
    };

    private void checkRegistrationCode() {
        String code = registrationCode.getText().toString().trim();
        if (!code.matches("[0-9]{8}")) {
            setStatus("Enter all 8 digits shown by the PS3.");
            return;
        }
        // The PS3 registration handshake is not implemented yet. Never pretend
        // that validating the format registers this Android device.
        registrationCode.setText("");
        setStatus("The 8-digit code format is valid. It was cleared and not saved. " +
                "PS3 device registration is not implemented yet; no request was sent to the console.");
    }

    private void testRemotePlayPort() {
        final String ip = host.getText().toString().trim();
        if (ip.isEmpty() || ip.contains(" ") || ip.contains("/")) {
            status.setText("Enter a valid PS3 IP address.");
            return;
        }
        status.setText("Checking TCP port 9293...");
        startWorker(() -> {
            try (Socket socket = new Socket()) {
                socket.connect(new InetSocketAddress(ip, 9293), 4000);
                setStatus("TCP 9293 is reachable. This confirms network access only; press START PREMO REMOTE PLAY to test registration and video.");
            } catch (Exception e) {
                setStatus("Port 9293 check failed: " + safeMessage(e));
            }
        }, "ps3-port-test");
    }

    private void downloadRegistry() {
        final String ip = host.getText().toString().trim();
        final String user = ftpUser.getText().toString();
        final String pass = ftpPassword.getText().toString();
        if (ip.isEmpty() || ip.contains(" ") || ip.contains("/")) {
            status.setText("Enter the PS3 IP address first.");
            return;
        }
        if (user.isEmpty()) {
            status.setText("Enter the FTP username configured on your PS3 FTP server.");
            return;
        }
        status.setText("Connecting to PS3 FTP server. Read-only download; no PS3 files will be changed.");
        startWorker(() -> {
            try {
                byte[] data = ftpDownload(ip, user, pass, "/dev_flash2/etc/xRegistry.sys");
                if (data.length < 16 || data[0] != (byte)0xBC || data[1] != (byte)0xAD
                        || data[2] != (byte)0xAD || data[3] != (byte)0xBC) {
                    throw new Exception("Downloaded file does not have a valid xRegistry.sys header.");
                }
                String registration = XRegistryReader.inspectAndProtect(this, data);
                setStatus("Registry downloaded, checked, and processed in memory (" + data.length +
                        " bytes). The raw registry was not saved. " + registration);
            } catch (Exception e) {
                setStatus("FTP backup failed: " + safeMessage(e) +
                        ". Check FTP is enabled, IP/user/password, and that /dev_flash2/etc/xRegistry.sys is readable.");
            } finally {
                runOnUiThread(() -> ftpPassword.setText(""));
            }
        }, "ps3-readonly-registry-download");
    }

    private byte[] ftpDownload(String ip, String user, String pass, String path) throws Exception {
        try (Socket control = new Socket()) {
            control.connect(new InetSocketAddress(ip, 21), 5000);
            control.setSoTimeout(10000);
            BufferedReader reader = new BufferedReader(new InputStreamReader(control.getInputStream(), StandardCharsets.ISO_8859_1));
            BufferedWriter writer = new BufferedWriter(new OutputStreamWriter(control.getOutputStream(), StandardCharsets.ISO_8859_1));
            int welcome = response(reader);
            if (welcome / 100 != 2) throw new Exception("FTP greeting rejected (" + welcome + ")");
            int login = command(reader, writer, "USER " + user);
            if (login == 331) login = command(reader, writer, "PASS " + pass);
            if (login / 100 != 2) throw new Exception("FTP login rejected (" + login + ")");
            int binary = command(reader, writer, "TYPE I");
            if (binary / 100 != 2) throw new Exception("FTP server refused binary mode (" + binary + ")");

            String passive = null;
            int epsv = command(reader, writer, "EPSV");
            if (epsv == 229) {
                String line = lastResponseLine;
                Matcher m = Pattern.compile("\\(\\|\\|\\|(\\d+)\\|\\)").matcher(line);
                if (m.find()) passive = ip + ":" + m.group(1);
            }
            if (passive == null) {
                int pasv = command(reader, writer, "PASV");
                if (pasv != 227) throw new Exception("FTP passive mode unavailable (" + pasv + ")");
                Matcher m = Pattern.compile("(\\d+),(\\d+),(\\d+),(\\d+),(\\d+),(\\d+)").matcher(lastResponseLine);
                if (!m.find()) throw new Exception("Could not read FTP passive port.");
                int port = Integer.parseInt(m.group(5)) * 256 + Integer.parseInt(m.group(6));
                passive = ip + ":" + port;
            }
            String[] hp = passive.split(":");
            Socket dataSocket = new Socket();
            dataSocket.connect(new InetSocketAddress(ip, Integer.parseInt(hp[1])), 7000);
            int retr = command(reader, writer, "RETR " + path);
            if (retr / 100 != 1) {
                dataSocket.close();
                throw new Exception("FTP RETR refused (" + retr + ")");
            }
            ByteArrayOutputStream out = new ByteArrayOutputStream();
            try (Socket ds = dataSocket; BufferedInputStream in = new BufferedInputStream(ds.getInputStream())) {
                byte[] buffer = new byte[8192];
                int n;
                while ((n = in.read(buffer)) != -1) {
                    out.write(buffer, 0, n);
                    if (out.size() > 1024 * 1024) throw new Exception("Download exceeded safety limit.");
                }
            }
            int complete = response(reader);
            if (complete / 100 != 2) throw new Exception("FTP transfer did not complete (" + complete + ")");
            command(reader, writer, "QUIT");
            return out.toByteArray();
        }
    }

    private String lastResponseLine = "";
    private int command(BufferedReader r, BufferedWriter w, String command) throws Exception {
        w.write(command);
        w.write("\r\n");
        w.flush();
        return response(r);
    }

    private int response(BufferedReader r) throws Exception {
        String line = r.readLine();
        if (line == null || line.length() < 3) throw new Exception("FTP server closed the connection.");
        lastResponseLine = line;
        int code;
        try { code = Integer.parseInt(line.substring(0, 3)); }
        catch (Exception e) { throw new Exception("Invalid FTP response."); }
        if (line.length() > 3 && line.charAt(3) == '-') {
            String end = line.substring(0, 3) + " ";
            while ((line = r.readLine()) != null) {
                lastResponseLine = line;
                if (line.startsWith(end)) break;
            }
        }
        return code;
    }

    private String safeMessage(Exception e) {
        String m = e.getMessage();
        return m == null ? e.getClass().getSimpleName() : m;
    }

    @Override protected void onDestroy() {
        if (worker != null) worker.interrupt();
        stopFramePolling();
        try { nativeStop(); } catch (Throwable ignored) { }
        super.onDestroy();
    }
}
