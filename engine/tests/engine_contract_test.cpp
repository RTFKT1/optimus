#include <array>
#include <cstdlib>

#include "optimus/engine.hpp"

class EchoEngine final : public optimus::InferenceEngine{
    public:
        optimus::FinishReason generate(const optimus::GenerationRequest& request,const optimus::TokenCallback& on_token) override {
            if(request.prompt.empty()) return optimus::FinishReason::InvalidRequest;

            for(std::size_t i = 0;i < request.max_new_tokens;i++){
                if(!on_token(request.prompt.back())) return optimus::FinishReason::Cancelled;
            }
            return optimus::FinishReason::MaxTokens;
        }
};

int main(){
    EchoEngine engine;

    const std::array<optimus::TokenId,2> prompt{1,2};
    int recieved = 0;

    const auto full = engine.generate({prompt,3},[&](optimus::TokenId){
        ++recieved;
        return true;
    });
    if(full != optimus::FinishReason::MaxTokens || recieved != 3) return EXIT_FAILURE;

    const auto stopped = engine.generate({prompt,3},[](optimus::TokenId){
        return false;
    });
    if(stopped != optimus::FinishReason::Cancelled) return EXIT_FAILURE;

    const auto empty = engine.generate({{},3},[](optimus::TokenId){
        return true;
    });
    if(empty != optimus::FinishReason::InvalidRequest) return EXIT_FAILURE;

    return EXIT_SUCCESS;
}