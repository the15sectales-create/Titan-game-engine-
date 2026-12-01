
#pragma once

#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <android/native_window.h>

#include "Renderer/Camera.h"
#include "Renderer/Cube.h"
#include "Renderer/Shader.h"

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

    Camera camera_;
    Cube cube_;
    Shader shader_;

    float rotation_ = 0.0f;
    GLint mvpLocation_ = -1;

    bool initialized_ = false;

    bool initializeScene();
    void renderScene();
};

}

