package com.windowsx.ps3mirror;

import java.io.DataInputStream;
import java.io.File;
import java.io.FileInputStream;
import java.security.KeyStore;
import javax.crypto.Cipher;
import javax.crypto.SecretKey;
import javax.crypto.spec.GCMParameterSpec;

/** Loads the app's locally encrypted PREMO registration without exporting secrets. */
final class PremoCredentials {
    static final class Data {
        final String nickname;
        final byte[] mac, id, key;
        Data(String nickname, byte[] mac, byte[] id, byte[] key) {
            this.nickname = nickname; this.mac = mac; this.id = id; this.key = key;
        }
    }

    private static final String ALIAS = "windowsx_premo_credentials_v1";
    private PremoCredentials() {}

    static Data load(File directory) throws Exception {
        File file = new File(directory, "premo_credentials.enc");
        if (!file.isFile() || file.length() < 32 || file.length() > 4096)
            throw new Exception("No encrypted Remote Play registration found. Download xRegistry first.");
        byte[] encrypted;
        byte[] iv;
        try (DataInputStream in = new DataInputStream(new FileInputStream(file))) {
            if (in.readByte() != 'W' || in.readByte() != 'X' ||
                in.readByte() != 'R' || in.readByte() != '1')
                throw new Exception("Encrypted registration file has an unknown format.");
            int ivLength = in.readUnsignedByte();
            if (ivLength != 12) throw new Exception("Invalid encrypted registration IV.");
            iv = new byte[ivLength];
            in.readFully(iv);
            encrypted = new byte[(int)file.length() - 5 - ivLength];
            in.readFully(encrypted);
        }
        KeyStore ks = KeyStore.getInstance("AndroidKeyStore");
        ks.load(null);
        java.security.Key stored = ks.getKey(ALIAS, null);
        if (!(stored instanceof SecretKey)) throw new Exception("Local encryption key is unavailable. Import xRegistry again.");
        Cipher cipher = Cipher.getInstance("AES/GCM/NoPadding");
        cipher.init(Cipher.DECRYPT_MODE, (SecretKey)stored, new GCMParameterSpec(128, iv));
        byte[] plain = cipher.doFinal(encrypted);
        try (DataInputStream in = new DataInputStream(new java.io.ByteArrayInputStream(plain))) {
            String nickname = in.readUTF();
            byte[] mac = new byte[6], id = new byte[16], key = new byte[16];
            in.readFully(mac); in.readFully(id); in.readFully(key);
            if (in.available() != 0) throw new Exception("Unexpected data in encrypted registration.");
            return new Data(nickname, mac, id, key);
        } finally {
            java.util.Arrays.fill(plain, (byte)0);
            java.util.Arrays.fill(encrypted, (byte)0);
            java.util.Arrays.fill(iv, (byte)0);
        }
    }
}
