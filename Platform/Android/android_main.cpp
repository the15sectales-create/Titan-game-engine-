#include <android_native_app_glue.h>
#include <android/log.h>

#define TITAN_LOG(...) \
    __android_log_print(ANDROID_LOG_INFO, "TITAN_ENGINE", __VA_ARGS__)

static void handleCommand(android_app* app, int32_t command) {
    switch (command) {
        case APP_CMD_INIT_WINDOW:
            TITAN_LOG("Android window initialized");
            break;
        case APP_CMD_TERM_WINDOW:
            TITAN_LOG("Android window terminated");
            break;
        default:
            break;
    }
}

extern "C" void android_main(android_app* app) {
    app_dummy();
    app->onAppCmd = handleCommand;

    TITAN_LOG("TITAN ENGINE started");

    while (!app->destroyRequested) {
        int events;
        android_poll_source* source = nullptr;

        int result = ALooper_pollAll(
            app->window ? 0 : -1,
            nullptr,
            &events,
            reinterpret_cast<void**>(&source)
        );

        if (result >= 0 && source != nullptr) {
            source->process(app, source);
        }
    }

    TITAN_LOG("TITAN ENGINE stopped");
}
