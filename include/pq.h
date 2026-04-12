#ifndef HUFFMANENCODING_PQ_H
#define HUFFMANENCODING_PQ_H

#include "node.h"
#include <cstdint>

// Min-heap priority queue ordered by node frequency.
class PriorityQueue {
public:
    PriorityQueue();

    bool enqueue(Node *node);
    Node *dequeue();
    uint32_t size() const;
    bool empty() const;

private:
    static constexpr uint32_t MAX_SIZE = 512;
    Node *heap[MAX_SIZE];
    uint32_t count;

    void sift_up(uint32_t index);
    void sift_down(uint32_t index);
};

#endif //HUFFMANENCODING_PQ_H
