#pragma once
#include <cstdint>

namespace optimus {

struct KvCacheShape {
    std::uint64_t layers;
    std::uint64_t kv_heads;
    std::uint64_t head_dim;
    std::uint64_t bytes_per_value;
};

constexpr std::uint64_t kv_cache_bytes(const KvCacheShape& s, std::uint64_t tokens) {
    return 2 * s.layers * s.kv_heads * s.head_dim * s.bytes_per_value * tokens;
}

}  // namespace optimus
