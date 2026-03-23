cmake_minimum_required(VERSION 4.1)
project(HuffmanEncoding)

set(CMAKE_CXX_STANDARD 20)

set(COMMON_HEADERS
        include/decode.h
        include/encode.h
        include/node.h
        include/pq.h
        include/stack.h
        include/io.h
        include/huffman.h
        include/defines.h
        include/header.h
        include/code.h
)

set(COMMON_SOURCES
        src/node.cpp
        src/pq.cpp
        src/stack.cpp
        src/code.cpp
        src/io.cpp
        src/huffman.cpp
)

add_executable(encode
        encode_main.cpp
        src/encode.cpp
        ${COMMON_HEADERS}
        ${COMMON_SOURCES}
)

add_executable(decode
        decode_main.cpp
        src/decode.cpp
        ${COMMON_HEADERS}
        ${COMMON_SOURCES}
)

target_include_directories(encode PRIVATE include)
target_include_directories(decode PRIVATE include)
