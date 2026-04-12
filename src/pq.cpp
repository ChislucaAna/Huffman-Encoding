#include "pq.h"
#include <utility>

PriorityQueue::PriorityQueue() : count(0) {}

bool PriorityQueue::enqueue(Node *node) {
    if (count >= MAX_SIZE) return false;
    heap[count] = node;
    sift_up(count);
    ++count;
    return true;
}

Node *PriorityQueue::dequeue() {
    if (count == 0) return nullptr;
    Node *min = heap[0];
    --count;
    if (count > 0) {
        heap[0] = heap[count];
        sift_down(0);
    }
    return min;
}

uint32_t PriorityQueue::size() const { return count; }

bool PriorityQueue::empty() const { return count == 0; }

void PriorityQueue::sift_up(uint32_t index) {
    while (index > 0) {
        uint32_t parent = (index - 1) / 2;
        if (heap[parent]->frequency > heap[index]->frequency) {
            std::swap(heap[parent], heap[index]);
            index = parent;
        } else {
            break;
        }
    }
}

void PriorityQueue::sift_down(uint32_t index) {
    while (true) {
        uint32_t smallest = index;
        uint32_t left  = 2 * index + 1;
        uint32_t right = 2 * index + 2;

        if (left  < count && heap[left]->frequency  < heap[smallest]->frequency) smallest = left;
        if (right < count && heap[right]->frequency < heap[smallest]->frequency) smallest = right;

        if (smallest != index) {
            std::swap(heap[index], heap[smallest]);
            index = smallest;
        } else {
            break;
        }
    }
}
