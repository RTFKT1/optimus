from collections.abc import Callable, Sequence
from dataclasses import dataclass
from enum import Enum,auto
from typing import Protocol

class FinishReason(Enum):
    END_OF_SEQUENCE = auto()
    MAX_TOKENS = auto()
    CANCELLED = auto()
    INVALID_REQUEST = auto()

@dataclass(frozen=True)
class GenerationRequest:
    prompt: Sequence[int]
    max_new_tokens: int

TokenCallback = Callable[[int],bool]

class InferenceEngine(Protocol):
    def generate(self, request: GenerationRequest, on_token: TokenCallback) -> FinishReason: ...