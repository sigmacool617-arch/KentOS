#include <jni.h>
#include <android/native_window.h>
#include <android/native_window_jni.h>
#include <pthread.h>
#include <stdint.h>
#include <unistd.h>

#define RGB(r,g,b) (0xFF000000u|((uint32_t)(b)<<16)|((uint32_t)(g)<<8)|(uint32_t)(r))

static ANativeWindow *win = NULL;
static pthread_t th;
static volatile int running = 0;
static volatile float tx = -1, ty = -1;
static volatile int touching = 0;

static void rect(uint32_t *px, int stride, int W, int H, int x, int y, int w, int h, uint32_t c) {
for (int j = y; j < y + h; j++) {
if (j < 0 || j >= H) continue;
for (int i = x; i < x + w; i++) {
if (i < 0 || i >= W) continue;
px[j * stride + i] = c;
}
}
}

static void *kernel_loop(void *arg) {
int frame = 0;
while (running) {
ANativeWindow_Buffer b;
if (ANativeWindow_lock(win, &b, NULL) == 0) {
uint32_t *px = (uint32_t *)b.bits;
int W = b.width, H = b.height, S = b.stride;
if (frame < 180) {
rect(px, S, W, H, 0, 0, W, H, RGB(8, 10, 20));
int s = W / 4;
rect(px, S, W, H, W / 2 - s / 2, H / 2 - s, s, s, RGB(60, 140, 255));
rect(px, S, W, H, W / 2 - s / 4, H / 2 - s * 3 / 4, s / 2, s / 2, RGB(8, 10, 20));
int bw = W * 6 / 10;
int bx = W / 2 - bw / 2;
int by = H / 2 + s / 2;
rect(px, S, W, H, bx, by, bw, 16, RGB(40, 44, 60));
rect(px, S, W, H, bx, by, bw * frame / 180, 16, RGB(60, 140, 255));
} else {
rect(px, S, W, H, 0, 0, W, H, RGB(20, 30, 50));
rect(px, S, W, H, 0, 0, W, 80, RGB(10, 14, 24));
rect(px, S, W, H, W / 10, H - 200, W * 8 / 10, 140, RGB(10, 14, 24));
if (touching) {
rect(px, S, W, H, (int)tx - 50, (int)ty - 50, 100, 100, RGB(255, 200, 60));
}
}
ANativeWindow_unlockAndPost(win);
}
usleep(16000);
frame++;
}
return NULL;
}

JNIEXPORT void JNICALL Java_com_minios_MainActivity_nativeStart(JNIEnv *env, jobject thiz, jobject surface) {
win = ANativeWindow_fromSurface(env, surface);
ANativeWindow_setBuffersGeometry(win, 0, 0, WINDOW_FORMAT_RGBA_8888);
running = 1;
pthread_create(&th, NULL, kernel_loop, NULL);
}

JNIEXPORT void JNICALL Java_com_minios_MainActivity_nativeStop(JNIEnv *env, jobject thiz) {
running = 0;
pthread_join(th, NULL);
ANativeWindow_release(win);
win = NULL;
}

JNIEXPORT void JNICALL Java_com_minios_MainActivity_nativeTouch(JNIEnv *env, jobject thiz, jfloat x, jfloat y, jint action) {
tx = x;
ty = y;
touching = (action != 1 && action != 3);
}
