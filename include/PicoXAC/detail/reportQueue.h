#pragma once

#include <array>
#include <cstddef>

namespace PicoXAC::detail {

template<typename T, std::size_t Capacity = 16>
class ReportQueue {
    static_assert(Capacity > 0, "Queue capacity must be greater than zero");

public:
    bool enqueue(const T &report) {
        if (full()) {
            return false;
        }

        buffer_[tail_] = report;
        tail_ = (tail_ + 1) % Capacity;
        ++size_;

        return true;
    }

    const T *front() const {
        if (empty()) {
            return nullptr;
        }

        return &buffer_[head_];
    }

    bool dequeue() {
        if (empty()) {
            return false;
        }

        head_ = (head_ + 1) % Capacity;
        --size_;

        return true;
    }

    bool empty() const {
        return size_ == 0;
    }

    bool full() const {
        return size_ == Capacity;
    }

    std::size_t size() const {
        return size_;
    }

private:
    std::array<T, Capacity> buffer_{};

    std::size_t head_ = 0;
    std::size_t tail_ = 0;
    std::size_t size_ = 0;
};

} // namespace PicoXAC::detail