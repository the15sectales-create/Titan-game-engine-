# TITAN ENGINE — Android C++ starter

This is the first real implementation milestone: Android NativeActivity bootstrap,
C++20 engine loop, clamped frame clock, fixed-step simulation, a minimal world,
and an aligned arena allocator.

## Build requirements
- Android Studio
- Android NDK (r25 or newer recommended)
- CMake 3.22+
- Android SDK platform/build tools

## Important
This starter is an engine foundation, not yet a rendered 3D game. The Vulkan
renderer, input mapping, asset pipeline, streaming, Jolt integration, vehicle
simulation, and gameplay are planned next modules. No photorealistic graphics
are claimed until the renderer and assets are implemented and tested.

## Build
Create an Android Studio Native C++ project, point its CMake configuration at
this repository's `CMakeLists.txt`, use `Android/AndroidManifest.xml` as the
application manifest, and set a supported ABI such as arm64-v8a.

The native app glue source is included from the NDK path in CMake.
