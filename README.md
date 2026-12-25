# OPTIMUS
A from-scratch LLM inference engine in C++ for Linux ARM64. Early development.

## Current state
- C++20 and CMake build with a KV cache sizing test
- Multi-stage Docker build
- GitHub Actions CI on ARM64

## Build and test
    cmake -S . -B build
    cmake --build build
    ctest --test-dir build --output-on-failure
