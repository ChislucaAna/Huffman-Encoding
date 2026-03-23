cmake_minimum_required(VERSION 4.1)
project(HuffmanEncoding)

set(CMAKE_CXX_STANDARD 20)

add_executable(HuffmanEncoding main.cpp
        include/encode.h
        include/node.h
        include/pq.h
        include/stack.h
        include/io.h
        include/huffman.h
        include/defines.h
        include/header.h
        src/node.cpp
        src/pq.cpp
        src/stack.cpp
        src/code.cpp
        src/io.cpp
        src/huffman.cpp
        src/encode.cpp
        src/decode.cpp
        include/code.h
)

target_include_directories(HuffmanEncoding PRIVATE include)
