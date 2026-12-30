from optimus_serving.engine import FinishReason, GenerationRequest, TokenCallback

class EchoEngine:
    def generate(self, request: GenerationRequest, on_token: TokenCallback) -> FinishReason:
        if not request.prompt:
            return FinishReason.INVALID_REQUEST

        for _ in range(request.max_new_tokens):
            if not on_token(request.prompt[-1]):
                return FinishReason.CANCELLED  

        return FinishReason.MAX_TOKENS


def test_streams_up_to_the_limit():
    received = []

    def collect(token: int) -> bool:
        received.append(token)
        return True

    reason = EchoEngine().generate(GenerationRequest([1,2],3), collect)
    assert reason is FinishReason.MAX_TOKENS
    assert received == [2,2,2]

def test_callback_can_cancel():
    reason = EchoEngine().generate(GenerationRequest([1],3), lambda _: False)
    assert reason is FinishReason.CANCELLED

def test_empty_prompt_is_rejected():
    reason = EchoEngine().generate(GenerationRequest([],3), lambda _: True)
    assert reason is FinishReason.INVALID_REQUEST