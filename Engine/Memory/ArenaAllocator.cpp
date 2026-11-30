
#include "Memory/ArenaAllocator.h"

#include <cstdint>
#include <limits>

namespace titan {

ArenaAllocator::ArenaAllocator(
    void* memory,
    std::size_t capacity
) noexcept
    : memory_(static_cast<std::byte*>(memory)),
      capacity_(capacity) {
}

void* ArenaAllocator::allocate(
    std::size_t bytes,
    std::size_t alignment
) {
    if (!memory_ || alignment == 0 ||
        (alignment & (alignment - 1)) != 0) {
        throw std::bad_alloc{};
    }

    const auto base =
        reinterpret_cast<std::uintptr_t>(memory_);

    if (offset_ > capacity_ ||
        base > std::numeric_limits<std::uintptr_t>::max() - offset_) {
        throw std::bad_alloc{};
    }

    const auto current = base + offset_;

    const auto remainder = current & (alignment - 1);
    const auto padding = remainder == 0
        ? 0
        : alignment - remainder;

    if (padding > capacity_ - offset_) {
        throw std::bad_alloc{};
    }

    if (bytes > capacity_ - offset_ - padding) {
        throw std::bad_alloc{};
    }

    offset_ += padding + bytes;

    return reinterpret_cast<void*>(
        current + padding
    );
}

}
