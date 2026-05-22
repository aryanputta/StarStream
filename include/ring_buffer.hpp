#ifndef STARSTREAM_RING_BUFFER_HPP
#define STARSTREAM_RING_BUFFER_HPP

#include <array>
#include <cstddef>

template <typename T, std::size_t Capacity>
class RingBuffer {
public:
    bool enqueue(const T& item) {
        if (size_ == Capacity) {
            return false;
        }
        entries_[tail_] = item;
        tail_ = (tail_ + 1) % Capacity;
        ++size_;
        return true;
    }

    bool dequeue(T& item) {
        if (size_ == 0) {
            return false;
        }
        item = entries_[head_];
        head_ = (head_ + 1) % Capacity;
        --size_;
        return true;
    }

    std::size_t size() const { return size_; }

private:
    std::array<T, Capacity> entries_{};
    std::size_t head_{0};
    std::size_t tail_{0};
    std::size_t size_{0};
};

#endif

