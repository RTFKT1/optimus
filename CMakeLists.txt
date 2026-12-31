cmake_minimum_required(VERSION 3.22)
project(optimus LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()

add_executable(kv_cache_test engine/tests/kv_cache_test.cpp)
target_include_directories(kv_cache_test PRIVATE engine/include)
target_compile_options(kv_cache_test PRIVATE -Wall -Wextra -Werror)
add_test(NAME kv_cache_test COMMAND kv_cache_test)

add_executable(engine_contract_test engine/tests/engine_contract_test.cpp)
target_include_directories(engine_contract_test PRIVATE engine/include)
target_compile_options(engine_contract_test PRIVATE -Wall -Wextra -Werror)
add_test(NAME engine_contract_test COMMAND engine_contract_test)

add_executable(tensor_test engine/tests/tensor_test.cpp)
target_include_directories(tensor_test PRIVATE engine/include)
target_compile_options(tensor_test PRIVATE -Wall -Wextra -Werror)
add_test(NAME tensor_test COMMAND tensor_test)

add_executable(matmul_test engine/tests/matmul_test.cpp)
target_include_directories(matmul_test PRIVATE engine/include)
target_compile_options(matmul_test PRIVATE -Wall -Wextra -Werror)
add_test(NAME matmul_test COMMAND matmul_test)
