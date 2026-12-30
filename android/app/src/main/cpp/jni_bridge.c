#include <jni.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include "premo.h"

static JavaVM *g_vm;
static jobject g_activity;
static jmethodID g_packet_method;
static premo_t *g_session;
static pthread_mutex_t g_lock = PTHREAD_MUTEX_INITIALIZER;

static void packet_cb(void *ctx, int kind, uint8_t magic, uint32_t clock, const uint8_t *data, int len) {
    (void)ctx;
    if (!g_vm || !g_activity || !g_packet_method || !data || len <= 0) return;
    JNIEnv *env = NULL;
    int attached = 0;
    if ((*g_vm)->GetEnv(g_vm, (void **)&env, JNI_VERSION_1_6) != JNI_OK) {
        if ((*g_vm)->AttachCurrentThread(g_vm, (void **)&env, NULL) != JNI_OK) return;
        attached = 1;
    }
    jbyteArray bytes = (*env)->NewByteArray(env, len);
    if (bytes) {
        (*env)->SetByteArrayRegion(env, bytes, 0, len, (const jbyte *)data);
        (*env)->CallVoidMethod(env, g_activity, g_packet_method, (jint)kind, (jint)magic, (jlong)clock, bytes);
        (*env)->DeleteLocalRef(env, bytes);
    }
    if ((*env)->ExceptionCheck(env)) (*env)->ExceptionClear(env);
    if (attached) (*g_vm)->DetachCurrentThread(g_vm);
}

JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *vm, void *reserved) {
    (void)reserved;
    g_vm = vm;
    return JNI_VERSION_1_6;
}

JNIEXPORT jboolean JNICALL
Java_com_windowsx_ps3mirror_MainActivity_nativeStart(JNIEnv *env, jobject thiz, jstring host,
        jstring nickname, jbyteArray mac, jbyteArray id, jbyteArray key) {
    if (!host || !mac || !id || !key) return JNI_FALSE;
    if ((*env)->GetArrayLength(env, mac) != 6 || (*env)->GetArrayLength(env, id) != 16 ||
        (*env)->GetArrayLength(env, key) != 16) return JNI_FALSE;
    pthread_mutex_lock(&g_lock);
    if (g_session) { pthread_mutex_unlock(&g_lock); return JNI_FALSE; }
    const char *h = (*env)->GetStringUTFChars(env, host, NULL);
    const char *n = nickname ? (*env)->GetStringUTFChars(env, nickname, NULL) : NULL;
    if (!h) { pthread_mutex_unlock(&g_lock); return JNI_FALSE; }
    premo_config cfg;
    memset(&cfg, 0, sizeof cfg);
    snprintf(cfg.host, sizeof cfg.host, "%s", h);
    snprintf(cfg.nickname, sizeof cfg.nickname, "%s", n ? n : "WINDOWS X");
    cfg.port = 9293;
    cfg.bitrate = 1024000;
    (*env)->GetByteArrayRegion(env, mac, 0, 6, (jbyte *)cfg.psp_mac);
    (*env)->GetByteArrayRegion(env, id, 0, 16, (jbyte *)cfg.psp_id);
    (*env)->GetByteArrayRegion(env, key, 0, 16, (jbyte *)cfg.pkey);
    (*env)->ReleaseStringUTFChars(env, host, h);
    if (n) (*env)->ReleaseStringUTFChars(env, nickname, n);
    jclass cls = (*env)->GetObjectClass(env, thiz);
    g_packet_method = (*env)->GetMethodID(env, cls, "onNativePacket", "(IIJ[B)V");
    if (!g_packet_method || (*env)->ExceptionCheck(env)) {
        (*env)->ExceptionClear(env);
        memset(&cfg, 0, sizeof cfg);
        pthread_mutex_unlock(&g_lock);
        return JNI_FALSE;
    }
    g_activity = (*env)->NewGlobalRef(env, thiz);
    premo_sink sink;
    memset(&sink, 0, sizeof sink);
    sink.on_packet = packet_cb;
    g_session = premo_start(&cfg, &sink);
    memset(&cfg, 0, sizeof cfg);
    if (!g_session) {
        if (g_activity) (*env)->DeleteGlobalRef(env, g_activity);
        g_activity = NULL;
        g_packet_method = NULL;
    }
    pthread_mutex_unlock(&g_lock);
    return g_session ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jstring JNICALL
Java_com_windowsx_ps3mirror_MainActivity_nativeStatus(JNIEnv *env, jobject thiz) {
    (void)thiz;
    char out[256] = "Not started";
    pthread_mutex_lock(&g_lock);
    if (g_session) premo_status(g_session, out, sizeof out);
    pthread_mutex_unlock(&g_lock);
    return (*env)->NewStringUTF(env, out);
}

JNIEXPORT void JNICALL
Java_com_windowsx_ps3mirror_MainActivity_nativeStop(JNIEnv *env, jobject thiz) {
    (void)thiz;
    pthread_mutex_lock(&g_lock);
    premo_t *p = g_session;
    g_session = NULL;
    if (p) premo_stop(p);
    if (g_activity) (*env)->DeleteGlobalRef(env, g_activity);
    g_activity = NULL;
    g_packet_method = NULL;
    pthread_mutex_unlock(&g_lock);
}
