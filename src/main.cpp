#include <android/log.h>
#include <thread>
#include <chrono>

#define LOG_TAG "SnipedXlient"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

void ClientMainThread() {
    LOGI("SnipedXlient native thread started!");
    std::this_thread::sleep_for(std::chrono::seconds(3));
    LOGI("SnipedXlient ready to initialize hooks...");
}

__attribute__((constructor))
void OnLibraryLoad() {
    LOGI("libsnipedxlient.so loaded into process!");
    std::thread(ClientMainThread).detach();
}
