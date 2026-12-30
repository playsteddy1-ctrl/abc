#pragma once

#include <array>
#include <cstddef>

namespace aetherium {

template <typename T, std::size_t Capacity>
class RingBuffer {
public:
    void Push(const T& item) noexcept {
        data_[head_] = item;
        head_ = (head_ + 1) % Capacity;
        if (count_ < Capacity) {
            ++count_;
        }
    }

    void Clear() noexcept {
        head_ = 0;
        count_ = 0;
    }

    [[nodiscard]] std::size_t Size() const noexcept { return count_; }
    [[nodiscard]] bool Empty() const noexcept { return count_ == 0; }
    [[nodiscard]] static constexpr std::size_t MaxSize() noexcept { return Capacity; }

    // Index 0 is oldest element, Size() - 1 is newest element.
    [[nodiscard]] const T& operator[](std::size_t idx) const noexcept {
        const std::size_t start = (head_ + Capacity - count_) % Capacity;
        return data_[(start + idx) % Capacity];
    }

private:
    std::array<T, Capacity> data_{};
    std::size_t head_ = 0;
    std::size_t count_ = 0;
};

} // namespace aetherium
