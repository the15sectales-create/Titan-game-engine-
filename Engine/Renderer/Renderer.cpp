
#include "Renderer.h"

namespace titan {

bool Renderer::initialize() {
    initialized = true;
    return true;
}

void Renderer::beginFrame() {
    if (!initialized) return;
}

void Renderer::endFrame() {
    if (!initialized) return;
}

void Renderer::shutdown() {
    initialized = false;
}

}
