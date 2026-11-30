
#include "Renderer/Renderer.h"

#include <EGL/eglext.h>

namespace titan {

Renderer::~Renderer() {
    shutdown();
}

bool Renderer::initialize(ANativeWindow* window) {
    if (initialized_ || window == nullptr) {
        return false;
    }

    display_ = eglGetDisplay(EGL_DEFAULT_DISPLAY);

    if (display_ == EGL_NO_DISPLAY) {
        return false;
    }

    if (!eglInitialize(display_, nullptr, nullptr)) {
        shutdown();
        return false;
    }

    const EGLint configAttributes[] = {
        EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
        EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT_KHR,
        EGL_RED_SIZE, 8,
        EGL_GREEN_SIZE, 8,
        EGL_BLUE_SIZE, 8,
        EGL_ALPHA_SIZE, 8,
        EGL_DEPTH_SIZE, 24,
        EGL_NONE
    };

    EGLConfig config;
    EGLint configCount = 0;

    if (!eglChooseConfig(
            display_,
            configAttributes,
            &config,
            1,
            &configCount) || configCount == 0) {
        shutdown();
        return false;
    }

    surface_ = eglCreateWindowSurface(
        display_, config, window, nullptr);

    if (surface_ == EGL_NO_SURFACE) {
        shutdown();
        return false;
    }

    const EGLint contextAttributes[] = {
        EGL_CONTEXT_CLIENT_VERSION, 3,
        EGL_NONE
    };

    context_ = eglCreateContext(
        display_, config, EGL_NO_CONTEXT, contextAttributes);

    if (context_ == EGL_NO_CONTEXT) {
        shutdown();
        return false;
    }

    if (!eglMakeCurrent(display_, surface_, surface_, context_)) {
        shutdown();
        return false;
    }

    glViewport(
        0, 0,
        ANativeWindow_getWidth(window),
        ANativeWindow_getHeight(window)
    );

    initialized_ = true;
    return true;
}

void Renderer::beginFrame() {
    if (!initialized_) return;

    glClearColor(0.08f, 0.10f, 0.16f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::endFrame() {
    if (!initialized_) return;

    eglSwapBuffers(display_, surface_);
}

void Renderer::shutdown() {
    initialized_ = false;

    if (display_ != EGL_NO_DISPLAY) {
        eglMakeCurrent(
            display_,
            EGL_NO_SURFACE,
            EGL_NO_SURFACE,
            EGL_NO_CONTEXT
        );

        if (context_ != EGL_NO_CONTEXT) {
            eglDestroyContext(display_, context_);
        }

        if (surface_ != EGL_NO_SURFACE) {
            eglDestroySurface(display_, surface_);
        }

        eglTerminate(display_);
    }

    display_ = EGL_NO_DISPLAY;
    surface_ = EGL_NO_SURFACE;
    context_ = EGL_NO_CONTEXT;
}

bool Renderer::isInitialized() const {
    return initialized_;
}

}
