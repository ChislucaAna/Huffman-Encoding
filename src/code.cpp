#include "code.h"
#include <cstring>

Code::Code() : top(0) {
    std::memset(bits, 0, sizeof(bits));
}

uint32_t Code::size() const { return top; }

bool Code::empty() const { return top == 0; }

bool Code::full() const { return top >= MAX_CODE_SIZE * 8u; }

bool Code::push_bit(uint8_t bit) {
    if (full()) return false;
    uint32_t byte_idx = top / 8;
    uint32_t bit_pos  = top % 8;
    if (bit) {
        bits[byte_idx] |=  (1u << bit_pos);
    } else {
        bits[byte_idx] &= ~(1u << bit_pos);
    }
    ++top;
    return true;
}

bool Code::pop_bit(uint8_t &out_bit) {
    if (empty()) return false;
    --top;
    uint32_t byte_idx = top / 8;
    uint32_t bit_pos  = top % 8;
    out_bit = (bits[byte_idx] >> bit_pos) & 1u;
    return true;
}

uint8_t Code::get_bit(uint32_t index) const {
    return (bits[index / 8] >> (index % 8)) & 1u;
}

const uint8_t *Code::get_bits() const { return bits; }
