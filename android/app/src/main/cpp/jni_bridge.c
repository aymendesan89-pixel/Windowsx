#include <jni.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include "rp_player.h"

static rp_player *g_player;
static pthread_mutex_t g_lock = PTHREAD_MUTEX_INITIALIZER;
static unsigned g_serial;

static void to_hex(const uint8_t *src, int n, char *dst) {
    static const char h[] = "0123456789abcdef";
    for (int i = 0; i < n; ++i) {
        dst[i * 2] = h[src[i] >> 4];
        dst[i * 2 + 1] = h[src[i] & 15];
    }
    dst[n * 2] = 0;
}

JNIEXPORT jboolean JNICALL
Java_com_windowsx_ps3mirror_MainActivity_nativeStart(JNIEnv *env, jobject thiz, jstring host,
        jstring nickname, jbyteArray mac, jbyteArray id, jbyteArray key) {
    (void)thiz;
    if (!host || !mac || !id || !key) return JNI_FALSE;
    if ((*env)->GetArrayLength(env, mac) != 6 || (*env)->GetArrayLength(env, id) != 16 ||
        (*env)->GetArrayLength(env, key) != 16) return JNI_FALSE;

    const char *h = (*env)->GetStringUTFChars(env, host, NULL);
    const char *n = nickname ? (*env)->GetStringUTFChars(env, nickname, NULL) : NULL;
    if (!h) return JNI_FALSE;
    uint8_t m[6], ident[16], k[16];
    (*env)->GetByteArrayRegion(env, mac, 0, 6, (jbyte *)m);
    (*env)->GetByteArrayRegion(env, id, 0, 16, (jbyte *)ident);
    (*env)->GetByteArrayRegion(env, key, 0, 16, (jbyte *)k);
    char mh[13], ih[33], kh[33];
    to_hex(m, 6, mh); to_hex(ident, 16, ih); to_hex(k, 16, kh);

    pthread_mutex_lock(&g_lock);
    if (g_player) { pthread_mutex_unlock(&g_lock); goto cleanup; }
    g_player = rp_start(h, ih, kh, mh, n ? n : "WINDOWS X", 1024000);
    g_serial = 0;
    pthread_mutex_unlock(&g_lock);

cleanup:
    memset(m, 0, sizeof m); memset(ident, 0, sizeof ident); memset(k, 0, sizeof k);
    memset(kh, 0, sizeof kh); memset(ih, 0, sizeof ih); memset(mh, 0, sizeof mh);
    (*env)->ReleaseStringUTFChars(env, host, h);
    if (n) (*env)->ReleaseStringUTFChars(env, nickname, n);
    return g_player ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jstring JNICALL
Java_com_windowsx_ps3mirror_MainActivity_nativeStatus(JNIEnv *env, jobject thiz) {
    (void)thiz;
    char out[256] = "Not started";
    pthread_mutex_lock(&g_lock);
    if (g_player) rp_status(g_player, out, sizeof out);
    pthread_mutex_unlock(&g_lock);
    return (*env)->NewStringUTF(env, out);
}

JNIEXPORT jboolean JNICALL
Java_com_windowsx_ps3mirror_MainActivity_nativeGetFrame(JNIEnv *env, jobject thiz,
        jbyteArray target, jintArray dimensions) {
    (void)thiz;
    if (!target || !dimensions || (*env)->GetArrayLength(env, dimensions) < 2) return JNI_FALSE;
    jsize cap = (*env)->GetArrayLength(env, target);
    jbyte *dst = (*env)->GetByteArrayElements(env, target, NULL);
    if (!dst) return JNI_FALSE;
    int w = 0, h = 0;
    unsigned serial = g_serial;
    int copied = 0;
    pthread_mutex_lock(&g_lock);
    if (g_player) copied = rp_video_copy(g_player, (uint8_t *)dst, cap, &w, &h, &serial);
    pthread_mutex_unlock(&g_lock);
    (*env)->ReleaseByteArrayElements(env, target, dst, copied ? 0 : JNI_ABORT);
    if (copied) {
        jint dims[2] = {w, h};
        (*env)->SetIntArrayRegion(env, dimensions, 0, 2, dims);
        g_serial = serial;
        return JNI_TRUE;
    }
    return JNI_FALSE;
}

JNIEXPORT void JNICALL
Java_com_windowsx_ps3mirror_MainActivity_nativeStop(JNIEnv *env, jobject thiz) {
    (void)env; (void)thiz;
    pthread_mutex_lock(&g_lock);
    rp_player *p = g_player;
    g_player = NULL;
    if (p) rp_stop(p);
    g_serial = 0;
    pthread_mutex_unlock(&g_lock);
}
