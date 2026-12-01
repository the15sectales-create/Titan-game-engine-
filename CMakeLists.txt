
cmake_minimum_required(VERSION 3.22.1)

project(TitanEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(ANDROID)

    add_library(titan_engine SHARED

        Engine/Core/Engine.cpp
        Engine/Core/Time.cpp

        Engine/Memory/ArenaAllocator.cpp

        Engine/World/World.cpp
        Engine/Renderer/Renderer.cpp
Engine/Renderer/Shader.cpp
Engine/Renderer/Cube.cpp
Engine/Renderer/Camera.cpp

        Engine/Renderer/Renderer.cpp
        
#include "Renderer/Shader.h"

#include <android/log.h>

#define SHADER_LOG(...) \
    __android_log_print(ANDROID_LOG_ERROR, "TITAN_SHADER", __VA_ARGS__)

namespace titan {

Shader::~Shader() {
    destroy();
}

GLuint Shader::compileShader(
    GLenum type,
    const char* source
) {
    GLuint shader = glCreateShader(type);

    if (shader == 0) {
        SHADER_LOG("Failed to create shader");
        return 0;
    }

    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint success = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success) {
        GLint length = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);

        if (length > 0) {
            char* log = new char[length];
            glGetShaderInfoLog(shader, length, nullptr, log);
            SHADER_LOG("Shader compilation error: %s", log);
            delete[] log;
        }

        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

bool Shader::create(
    const char* vertexSource,
    const char* fragmentSource
) {
    destroy();

    if (!vertexSource || !fragmentSource) {
        return false;
    }

    GLuint vertex = compileShader(
        GL_VERTEX_SHADER, vertexSource
    );

    if (!vertex) return false;

    GLuint fragment = compileShader(
        GL_FRAGMENT_SHADER, fragmentSource
    );

    if (!fragment) {
        glDeleteShader(vertex);
        return false;
    }

    program_ = glCreateProgram();

    if (!program_) {
        glDeleteShader(vertex);
        glDeleteShader(fragment);
        return false;
    }

    glAttachShader(program_, vertex);
    glAttachShader(program_, fragment);
    glLinkProgram(program_);

    GLint success = GL_FALSE;
    glGetProgramiv(program_, GL_LINK_STATUS, &success);

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    if (!success) {
        GLint length = 0;
        glGetProgramiv(program_, GL_INFO_LOG_LENGTH, &length);

        if (length > 0) {
            char* log = new char[length];
            glGetProgramInfoLog(program_, length, nullptr, log);
            SHADER_LOG("Program linking error: %s", log);
            delete[] log;
        }

        destroy();
        return false;
    }

    return true;
}

void Shader::use() const {
    if (program_) {
        glUseProgram(program_);
    }
}

void Shader::destroy() {
    if (program_) {
        glDeleteProgram(program_);
        program_ = 0;
    }
}

GLuint Shader::getProgram() const {
    return program_;
}

}


        Platform/Android/android_main.cpp

        "${ANDROID_NDK}/sources/android/native_app_glue/android_native_app_glue.c"
    )

    target_include_directories(titan_engine PRIVATE
        Engine
        "${ANDROID_NDK}/sources/android/native_app_glue"
    )

    target_compile_definitions(titan_engine PRIVATE
        TITAN_ANDROID=1
    )

    target_link_libraries(titan_engine
        android
        log
        EGL
        GLESv3
    )

else()

    message(FATAL_ERROR
        "TITAN ENGINE currently targets Android."
    )

endif()

