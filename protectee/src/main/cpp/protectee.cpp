#include <jni.h>
#include <string>
#include "android/log.h"

#define LOG_TAG "RainbowGuardProtectee"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

__attribute__((constructor))
void protectee_constructor() {
    LOGI("protectee ctor");
}

extern "C" int protectee_func1(int x, int y) {
    return x + y;
}