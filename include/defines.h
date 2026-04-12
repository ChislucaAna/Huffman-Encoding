#ifndef HUFFMANENCODING_DEFINES_H
#define HUFFMANENCODING_DEFINES_H

#include <cstdint>

inline constexpr std::uint32_t BLOCK = 4096;
inline constexpr std::uint32_t ALPHABET = 256;
inline constexpr std::uint32_t MAGIC = 0xDEADEAEF;
inline constexpr std::uint32_t MAX_CODE_SIZE = ALPHABET / 8;
inline constexpr std::uint32_t MAX_TREE_SIZE = 3 * ALPHABET - 1;

#endif // HUFFMANENCODING_DEFINES_H
