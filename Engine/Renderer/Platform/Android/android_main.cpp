
#include <android_native_app_glue.h>
#include <android/log.h>

#include "Renderer/Renderer.h"

#define TITAN_LOG(...) \
    __android_log_print(ANDROID_LOG_INFO, "TITAN_ENGINE", __VA_ARGS__)

struct AppState {
    titan::Renderer renderer;
};

static void handleCommand(android_app* app, int32_t command) {
    auto* state = static_cast<AppState*>(app->userData);

    if (state == nullptr) return;

    switch (command) {
        case APP_CMD_INIT_WINDOW:
            TITAN_LOG("Initializing renderer");

            if (app->window &&
                state->renderer.initialize(app->window)) {
                TITAN_LOG("Renderer initialized");
            } else {
                TITAN_LOG("Renderer initialization failed");
            }
            break;

        case APP_CMD_TERM_WINDOW:
            state->renderer.shutdown();
            TITAN_LOG("Renderer shut down");
            break;

        case APP_CMD_GAINED_FOCUS:
            TITAN_LOG("Application gained focus");
            break;

        case APP_CMD_LOST_FOCUS:
            TITAN_LOG("Application lost focus");
            break;

        default:
            break;
    }
}

extern "C" void android_main(android_app* app) {
    app_dummy();

    AppState state;
    app->userData = &state;
    app->onAppCmd = handleCommand;

    TITAN_LOG("TITAN ENGINE started");

    while (!app->destroyRequested) {
        int events;
        android_poll_source* source = nullptr;

        const int timeout = app->window ? 0 : -1;

        const int result = ALooper_pollAll(
            timeout,
            nullptr,
            &events,
            reinterpret_cast<void**>(&source)
        );

        if (result >= 0 && source != nullptr) {
            source->process(app, source);
        }

        if (state.renderer.isInitialized()) {
            state.renderer.beginFrame();
            state.renderer.endFrame();
        }
    }

    state.renderer.shutdown();
    TITAN_LOG("TITAN ENGINE stopped");
}
