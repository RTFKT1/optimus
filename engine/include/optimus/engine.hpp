#pragma once
#include <cstddef>
#include <cstdint>
#include <functional>
#include <span>

namespace optimus {
    using TokenId = std::int32_t;

    struct GenerationRequest{
        std::span<const TokenId> prompt;
        std::size_t max_new_tokens;
    };

    enum class FinishReason{
    EndOfSequence,
    MaxTokens,
    Cancelled,
    InvalidRequest
};

    using TokenCallback = std::function<bool(TokenId)>;

    class InferenceEngine{
        public:
            virtual ~InferenceEngine() = default;
            virtual FinishReason generate(const GenerationRequest& request,
                                           const TokenCallback &on_token) = 0; 
    };

}



