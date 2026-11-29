
#pragma once

#include <cstddef>
#include <new>
#include <type_traits>
#include <utility>

namespace titan {

class ArenaAllocator final {
public:
    ArenaAllocator(
        void* memory,
        std::size_t capacity
    ) noexcept;

    void* allocate(
        std::size_t bytes,
        std::size_t alignment
    );

    template<class T, class... Args>
    T* make(Args&&... args) {
        static_assert(!std::is_array_v<T>);

        return new (allocate(sizeof(T), alignof(T)))
            T(std::forward<Args>(args)...);
    }

    void reset() noexcept {
        offset_ = 0;
    }

    std::size_t used() const noexcept {
        return offset_;
    }

    std::size_t capacity() const noexcept {
        return capacity_;
    }

private:
    std::byte* memory_ = nullptr;
    std::size_t capacity_ = 0;
    std::size_t offset_ = 0;
};

}
