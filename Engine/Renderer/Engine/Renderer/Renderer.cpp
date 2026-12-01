
#include "Renderer/Renderer.h"

#include <EGL/eglext.h>
#include <cmath>

namespace titan {

namespace {

void multiplyMatrices(
    const float* a,
    const float* b,
    float* result
) {
    for (int column = 0; column < 4; ++column) {
        for (int row = 0; row < 4; ++row) {
            result[column * 4 + row] = 0.0f;

            for (int k = 0; k < 4; ++k) {
                result[column * 4 + row] +=
                    a[k * 4 + row] * b[column * 4 + k];
            }
        }
    }
}

}

Renderer::~Renderer() {
    shutdown();
}

bool Renderer::initialize(ANativeWindow* window) {
    if (initialized_ || window == nullptr) return false;

    display_ = eglGetDisplay(EGL_DEFAULT_DISPLAY);

    if (display_ == EGL_NO_DISPLAY ||
        !eglInitialize(display_, nullptr, nullptr)) {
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
        display_, configAttributes,
        &config, 1, &configCount
    ) || configCount == 0) {
        shutdown();
        return false;
    }

    surface_ = eglCreateWindowSurface(
        display_, config, window, nullptr
    );

    if (surface_ == EGL_NO_SURFACE) {
        shutdown();
        return false;
    }

    const EGLint contextAttributes[] = {
        EGL_CONTEXT_CLIENT_VERSION, 3,
        EGL_NONE
    };

    context_ = eglCreateContext(
        display_, config, EGL_NO_CONTEXT, contextAttributes
    );

    if (context_ == EGL_NO_CONTEXT ||
        !eglMakeCurrent(display_, surface_, surface_, context_)) {
        shutdown();
        return false;
    }

    const int width = ANativeWindow_getWidth(window);
    const int height = ANativeWindow_getHeight(window);

    glViewport(0, 0, width, height);

    camera_.setPerspective(
        60.0f,
        height > 0 ? static_cast<float>(width) / height : 1.0f,
        0.1f,
        1000.0f
    );

    initialized_ = true;

    if (!initializeScene()) {
        shutdown();
        return false;
    }

    return true;
}

bool Renderer::initializeScene() {
    const char* vertexShader = R"(
        #version 300 es
        layout(location = 0) in vec3 aPosition;
        uniform mat4 uMVP;

        void main() {
            gl_Position = uMVP * vec4(aPosition, 1.0);
        }
    )";

    const char* fragmentShader = R"(
        #version 300 es
        precision mediump float;
        uniform vec4 uColor;
        out vec4 FragColor;

        void main() {
            FragColor = uColor;
        }
    )";

    if (!shader_.create(vertexShader, fragmentShader)) {
        return false;
    }

    if (!cube_.initialize()) {
        return false;
    }

    mvpLocation_ = glGetUniformLocation(
        shader_.getProgram(), "uMVP"
    );

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    return mvpLocation_ >= 0;
}

void Renderer::beginFrame() {
    if (!initialized_) return;

    glClearColor(0.08f, 0.10f, 0.16f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    renderScene();
}

void Renderer::renderScene() {
    if (!initialized_) return;

    rotation_ += 0.01f;

    const float c = std::cos(rotation_);
    const float s = std::sin(rotation_);

    float model[16] = {
         c, 0.0f, -s, 0.0f,
         0.0f, 1.0f, 0.0f, 0.0f,
         s, 0.0f, c, 0.0f,
         0.0f, 0.0f, 0.0f, 1.0f
    };

    float viewModel[16];
    float mvp[16];

    multiplyMatrices(
        camera_.getViewMatrix(),
        model,
        viewModel
    );

    multiplyMatrices(
        camera_.getProjectionMatrix(),
        viewModel,
        mvp
    );

    shader_.use();

    glUniformMatrix4fv(
        mvpLocation_, 1, GL_FALSE, mvp
    );

    const GLint colorLocation = glGetUniformLocation(
        shader_.getProgram(), "uColor"
    );

    glUniform4f(
        colorLocation, 0.15f, 0.55f, 1.0f, 1.0f
    );

    cube_.draw();
}

void Renderer::endFrame() {
    if (initialized_) {
        eglSwapBuffers(display_, surface_);
    }
}

void Renderer::shutdown() {
    cube_.destroy();
    shader_.destroy();

    initialized_ = false;
    mvpLocation_ = -1;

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

