#include <jni.h>
#include <string>
#include <android/log.h>
#include <cstdio>
#include <memory>
#include <stdexcept>
#include <chrono>
#include <thread>
#include <atomic>
#include <time.h>
#include <sys/time.h>
#include "include/elf_loader.h"

const char *get_protectee_path(JNIEnv *env) {
    // 获取 MainActivity 类
    jclass mainActivityClass = env->FindClass("com/tcc0lin/rainbowguard/MainActivity");
    if (mainActivityClass == NULL) {
        LOGI("Failed to find MainActivity class");
        return "";
    }

    // 获取 getSoFilePath 方法
    jmethodID getSoFilePathMethod = env->GetStaticMethodID(mainActivityClass, "getSoFilePath",
                                                           "()Ljava/lang/String;");
    if (getSoFilePathMethod == NULL) {
        LOGI("Failed to find getSoFilePath method");
        return "";
    }

    // 调用 getSoFilePath 方法获取 so 文件路径
    jstring jSoFilePath = (jstring) env->CallStaticObjectMethod(mainActivityClass,
                                                                getSoFilePathMethod);
    if (jSoFilePath == NULL) {
        LOGI("Failed to get SO file path");
        return "";
    }

    // 将 Java 字符串转换为 C 字符串
    const char *soFilePath = env->GetStringUTFChars(jSoFilePath, NULL);
    return soFilePath;
}

int (*protectee_func1)(int, int) = nullptr;

extern "C" JNIEXPORT jstring JNICALL
Java_com_tcc0lin_rainbowguard_MainActivity_stringFromJNI(JNIEnv *env, jobject thiz) {
    const char *soFilePath = get_protectee_path(env);
    if (soFilePath == NULL) {
        LOGI("Failed to convert SO file path to C string");
        return env->NewStringUTF("Failed to convert SO file path to C string");
    }

    LOGI("Loading SO file from: %s", soFilePath);

    ElfLoader loader;
    if (!loader.load_library(soFilePath)) {
        return env->NewStringUTF("Failed to load SO file");
    }
    void *test_func = loader.find_symbol("protectee_func1");
    if (test_func) {
        LOGI("Found protectee_func1 at %p\n", test_func);
        protectee_func1 = (int (*)(int, int)) test_func;
        LOGI("Testing protectee_func1: 1 + 1 = %d\n", protectee_func1(1, 1));
    } else {
        LOGI("Failed to find protectee_func1\n");
    }
    return env->NewStringUTF("Hello from JNI!");
}


