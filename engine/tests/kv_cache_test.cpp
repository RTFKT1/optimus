#include <cstdlib>
#include <iostream>

#include "optimus/kv_cache.hpp"

int main() {
    const optimus::KvCacheShape qwen3_8b{36, 8, 128, 2};

    if (optimus::kv_cache_bytes(qwen3_8b, 1) != 147456 ||
        optimus::kv_cache_bytes(qwen3_8b, 4096) != 603979776) {
        std::cerr << "kv_cache_bytes returned the wrong size\n";
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
