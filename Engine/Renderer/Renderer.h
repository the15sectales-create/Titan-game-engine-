#pragma once

#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <android/native_window.h>

namespace titan {

class Renderer {
public:
    Renderer() = default;
    ~Renderer();

    bool initialize(ANativeWindow* window);
    void beginFrame();
    void endFrame();
    void shutdown();

    bool isInitialized() const;

private:
    EGLDisplay display_ = EGL_NO_DISPLAY;
    EGLSurface surface_ = EGL_NO_SURFACE;
    EGLContext context_ = EGL_NO_CONTEXT;

    bool initialized_ = false;
};

}
