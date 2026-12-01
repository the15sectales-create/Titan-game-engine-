
cmake_minimum_required(VERSION 3.22.1)

project(TitanEngine LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT ANDROID)
    message(FATAL_ERROR "TITAN ENGINE currently targets Android.")
endif()

add_library(titan_engine SHARED

    Engine/Core/Engine.cpp
    Engine/Core/Time.cpp

    Engine/Memory/ArenaAllocator.cpp

    Engine/World/World.cpp

    Engine/Renderer/Renderer.cpp
    Engine/Renderer/Shader.cpp
    Engine/Renderer/Cube.cpp
    Engine/Renderer/Camera.cpp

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

target_link_libraries(titan_engine PRIVATE
    android
    log
    EGL
    GLESv3
)

