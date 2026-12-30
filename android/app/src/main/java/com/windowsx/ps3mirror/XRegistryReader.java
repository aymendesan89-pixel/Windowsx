package com.windowsx.ps3mirror;

import android.content.Context;
import android.security.keystore.KeyGenParameterSpec;
import android.security.keystore.KeyProperties;

import java.io.ByteArrayOutputStream;
import java.io.DataOutputStream;
import java.io.File;
import java.io.FileOutputStream;
import java.nio.charset.StandardCharsets;
import java.security.KeyStore;
import java.util.HashMap;
import java.util.Map;
import javax.crypto.Cipher;
import javax.crypto.KeyGenerator;
import javax.crypto.SecretKey;

/** Strict, read-only xRegistry parser. Secrets are encrypted before being stored locally. */
final class XRegistryReader {
    private static final byte[] MAGIC = {(byte)0xBC, (byte)0xAD, (byte)0xAD, (byte)0xBC};
    private static final byte[] TERM = {(byte)0xAA, (byte)0xBB, (byte)0xCC, (byte)0xDD, (byte)0xEE};
    private static final String STORE_ALIAS = "windowsx_premo_credentials_v1";

    private XRegistryReader() {}

    static String inspectAndProtect(Context context, byte[] b) throws Exception {
        if (b == null || b.length < 0x10000 || b.length > 1024 * 1024) throw new Exception("Unexpected xRegistry size.");
        for (int i = 0; i < 4; i++) if (b[i] != MAGIC[i]) throw new Exception("Invalid xRegistry header.");

        Map<Integer, String> keys = new HashMap<>();
        int p = 0x10;
        while (!matches(b, p, TERM)) {
            if (p + 6 > b.length) throw new Exception("Key table is truncated.");
            int len = u16(b, p + 2);
            if (len <= 0 || p + 6 + len > b.length) throw new Exception("Invalid key length.");
            if (b[p + 5] != '/') throw new Exception("Unexpected key table entry.");
            String name = new String(b, p + 5, len, StandardCharsets.US_ASCII);
            if (b[p + 5 + len] != 0) throw new Exception("Key terminator is missing.");
            keys.put(p - 0x10, name);
            p += 6 + len;
        }
        if (p + 5 > b.length) throw new Exception("Key table terminator is missing.");

        int valueStart;
        if (b[0xFFF0] == 0x4D && b[0xFFF1] == 0x26) {
            valueStart = 0xFFF2;
        } else {
            valueStart = -1;
            for (int i = p; i + 2 < b.length; i++) {
                if (b[i] == 0x4D && b[i + 1] == 0x26 && b[i + 2] == 0) {
                    valueStart = i + 2;
                    break;
                }
            }
            if (valueStart < 0) throw new Exception("Value table marker was not found.");
        }

        Map<String, byte[]> values = new HashMap<>();
        ByteArrayOutputStream roundTrip = new ByteArrayOutputStream();
        p = valueStart;
        int entries = 0;
        while (!matches(b, p, TERM)) {
            if (p + 10 > b.length) throw new Exception("Value table is truncated.");
            int flags = u16(b, p);
            int keyOffset = u16(b, p + 2);
            int unknown = u16(b, p + 4);
            int len = u16(b, p + 6);
            int type = b[p + 8] & 0xFF;
            if (p + 10 + len > b.length) throw new Exception("Invalid value length.");
            roundTrip.write((flags >>> 8) & 255); roundTrip.write(flags & 255);
            roundTrip.write((keyOffset >>> 8) & 255); roundTrip.write(keyOffset & 255);
            roundTrip.write((unknown >>> 8) & 255); roundTrip.write(unknown & 255);
            roundTrip.write((len >>> 8) & 255); roundTrip.write(len & 255);
            roundTrip.write(type); roundTrip.write(b, p + 9, len + 1);
            String name = keys.get(keyOffset);
            if (name != null && flags != 0x7A) {
                byte[] value = new byte[len];
                System.arraycopy(b, p + 9, value, 0, len);
                values.put(name, value);
            }
            p += 10 + len;
            if (++entries > 20000) throw new Exception("Value table entry limit exceeded.");
        }
        byte[] rebuilt = roundTrip.toByteArray();
        if (rebuilt.length != p - valueStart) throw new Exception("Value table round-trip length mismatch.");
        for (int i = 0; i < rebuilt.length; i++) if (rebuilt[i] != b[valueStart + i])
            throw new Exception("Value table round-trip check failed.");

        int complete = 0, empty = 0, partial = 0, malformed = 0;
        StringBuilder report = new StringBuilder();
        for (int slot = 1; slot <= 8; slot++) {
            String base = String.format(java.util.Locale.ROOT, "/setting/premo/psp%02d/", slot);
            byte[] nickname = values.get(base + "nickname");
            byte[] mac = values.get(base + "macAddress");
            byte[] id = values.get(base + "id");
            byte[] key = values.get(base + "key");
            byte[] keyType = values.get(base + "keyType");
            int present = (nickname != null ? 1 : 0) + (mac != null ? 1 : 0)
                    + (id != null ? 1 : 0) + (key != null ? 1 : 0) + (keyType != null ? 1 : 0);
            if (present == 0) continue;
            if (present != 5) {
                partial++;
                appendSlot(report, slot, "entries " + present + "/5");
                continue;
            }
            boolean lengthsOk = (mac.length == 0 || mac.length == 6)
                    && (id.length == 0 || id.length == 16)
                    && (key.length == 0 || key.length == 16);
            if (!lengthsOk) {
                malformed++;
                appendSlot(report, slot, "unexpected field lengths");
                continue;
            }
            if (mac.length == 6 && id.length == 16 && key.length == 16
                    && hasNonZero(id) && hasNonZero(key)) {
                int nickLength = 0;
                while (nickLength < nickname.length && nickname[nickLength] != 0) nickLength++;
                String nick = new String(nickname, 0, nickLength, StandardCharsets.UTF_8).trim();
                protect(context, nick, mac, id, key);
                complete++;
                return "Found an existing Remote Play registration (slot " + slot
                        + "). Credentials encrypted and saved only in this app. No PS3 data was changed.";
            }
            if ((mac.length == 0 || mac.length == 6) && (id.length == 0 || !hasNonZero(id))
                    && (key.length == 0 || !hasNonZero(key))) {
                empty++;
                appendSlot(report, slot, "empty registration fields");
            } else {
                partial++;
                appendSlot(report, slot, "incomplete registration fields");
            }
        }
        String summary = "PREMO registry diagnostic: " + complete + " complete, " + empty
                + " empty, " + partial + " partial, " + malformed + " malformed slot(s).";
        if (report.length() > 0) summary += " " + report;
        return summary + " No registration was created and no PS3 files were changed.";
    }

    private static void appendSlot(StringBuilder report, int slot, String message) {
        if (report.length() > 0) report.append(" ");
        report.append("psp").append(String.format(java.util.Locale.ROOT, "%02d", slot))
                .append(": ").append(message).append(".");
    }

    private static void protect(Context context, String nickname, byte[] mac, byte[] id, byte[] pkey) throws Exception {
        ByteArrayOutputStream bytes = new ByteArrayOutputStream();
        try (DataOutputStream out = new DataOutputStream(bytes)) {
            out.writeUTF(nickname);
            out.write(mac);
            out.write(id);
            out.write(pkey);
        }

        SecretKey secret = loadOrCreateKey();
        Cipher cipher = Cipher.getInstance("AES/GCM/NoPadding");
        cipher.init(Cipher.ENCRYPT_MODE, secret);
        byte[] encrypted = cipher.doFinal(bytes.toByteArray());
        byte[] iv = cipher.getIV();

        File target = new File(context.getFilesDir(), "premo_credentials.enc");
        File temp = new File(context.getFilesDir(), "premo_credentials.enc.tmp");
        try (FileOutputStream out = new FileOutputStream(temp)) {
            out.write(new byte[]{'W','X','R','1'});
            out.write(iv.length);
            out.write(iv);
            out.write(encrypted);
            out.getFD().sync();
        }
        if (target.exists() && !target.delete()) throw new Exception("Could not replace encrypted credential file.");
        if (!temp.renameTo(target)) throw new Exception("Could not finalize encrypted credential file.");
    }

    private static SecretKey loadOrCreateKey() throws Exception {
        KeyStore ks = KeyStore.getInstance("AndroidKeyStore");
        ks.load(null);
        java.security.Key existing = ks.getKey(STORE_ALIAS, null);
        if (existing instanceof SecretKey) return (SecretKey) existing;
        KeyGenerator gen = KeyGenerator.getInstance(KeyProperties.KEY_ALGORITHM_AES, "AndroidKeyStore");
        gen.init(new KeyGenParameterSpec.Builder(STORE_ALIAS,
                KeyProperties.PURPOSE_ENCRYPT | KeyProperties.PURPOSE_DECRYPT)
                .setBlockModes(KeyProperties.BLOCK_MODE_GCM)
                .setEncryptionPaddings(KeyProperties.ENCRYPTION_PADDING_NONE)
                .setRandomizedEncryptionRequired(true)
                .build());
        return gen.generateKey();
    }

    private static boolean hasNonZero(byte[] a) {
        for (byte v : a) if (v != 0) return true;
        return false;
    }

    private static int u16(byte[] b, int p) {
        return ((b[p] & 0xFF) << 8) | (b[p + 1] & 0xFF);
    }

    private static boolean matches(byte[] b, int p, byte[] pattern) {
        if (p < 0 || p + pattern.length > b.length) return false;
        for (int i = 0; i < pattern.length; i++) if (b[p + i] != pattern[i]) return false;
        return true;
    }
}
