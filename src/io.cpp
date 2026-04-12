#include "io.h"
#include <cstring>

// ===========================================================================
// BitWriter
// ===========================================================================

BitWriter::BitWriter(std::ofstream &out)
    : out(out), bit_index(0), total_bytes(0) {
    std::memset(buf, 0, sizeof(buf));
}

BitWriter::~BitWriter() {
    flush();
}

void BitWriter::write_code(const Code &code) {
    uint32_t sz = code.size();
    for (uint32_t i = 0; i < sz; ++i) {
        uint8_t bit    = code.get_bit(i);
        uint32_t byte_idx = bit_index / 8;
        uint32_t bit_pos  = bit_index % 8;

        if (bit) {
            buf[byte_idx] |=  (1u << bit_pos);
        } else {
            buf[byte_idx] &= ~(1u << bit_pos);
        }

        ++bit_index;

        if (bit_index == BLOCK * 8u) {
            flush_full_block();
        }
    }
}

void BitWriter::flush() {
    if (bit_index > 0) {
        uint32_t bytes = (bit_index + 7) / 8;
        // Remaining high bits in the last byte are already 0 (buffer is
        // always zeroed after each flush_full_block / at construction).
        out.write(reinterpret_cast<const char *>(buf), bytes);
        total_bytes += bytes;
        bit_index = 0;
        std::memset(buf, 0, sizeof(buf));
    }
}

void BitWriter::flush_full_block() {
    out.write(reinterpret_cast<const char *>(buf), BLOCK);
    total_bytes += BLOCK;
    bit_index = 0;
    std::memset(buf, 0, sizeof(buf));
}

uint64_t BitWriter::bytes_written() const { return total_bytes; }

// ===========================================================================
// BitReader
// ===========================================================================

BitReader::BitReader(std::ifstream &in)
    : in(in), bit_index(0), bits_available(0), total_bytes(0) {}

bool BitReader::fill_buffer() {
    in.read(reinterpret_cast<char *>(buf), BLOCK);
    uint32_t n = static_cast<uint32_t>(in.gcount());
    if (n == 0) return false;
    bits_available = n * 8;
    total_bytes   += n;
    bit_index      = 0;
    return true;
}

bool BitReader::read_bit(uint8_t &out_bit) {
    if (bit_index >= bits_available) {
        if (!fill_buffer()) return false;
    }

    uint32_t byte_idx = bit_index / 8;
    uint32_t bit_pos  = bit_index % 8;
    out_bit = (buf[byte_idx] >> bit_pos) & 1u;
    ++bit_index;
    return true;
}

uint64_t BitReader::bytes_read() const { return total_bytes; }
