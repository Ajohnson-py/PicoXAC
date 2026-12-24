#include "PicoXAC/detail/reportQueue.h"

#include <cassert>
#include <iostream>

int main() {
    PicoXAC::detail::ReportQueue<int, 3> queue;

    // Test initial state.
    assert(queue.empty());
    assert(!queue.full());
    assert(queue.size() == 0);

    // Test operations on an empty queue.
    assert(queue.front() == nullptr);
    assert(!queue.dequeue());

    // Verify empty queue remains unchanged.
    assert(queue.empty());
    assert(queue.size() == 0);

    // Test enqueueing elements.
    assert(queue.enqueue(10));
    assert(queue.enqueue(20));
    assert(queue.enqueue(30));

    assert(queue.size() == 3);
    assert(queue.full());

    // Test enqueueing when full.
    assert(!queue.enqueue(40));
    assert(queue.size() == 3);

    // Test FIFO behavior.
    assert(*queue.front() == 10);
    assert(queue.dequeue());
    assert(*queue.front() == 20);

    // Test circular-buffer wraparound.
    assert(queue.enqueue(40));

    assert(*queue.front() == 20);
    assert(queue.dequeue());

    assert(*queue.front() == 30);
    assert(queue.dequeue());

    assert(*queue.front() == 40);
    assert(queue.dequeue());

    // Test state after removing all elements.
    assert(queue.empty());
    assert(!queue.full());
    assert(queue.size() == 0);
    assert(queue.front() == nullptr);

    // Test dequeueing again after becoming empty.
    assert(!queue.dequeue());
    assert(queue.empty());

    std::cout << "All ReportQueue tests passed!\n";

    return 0;
}
