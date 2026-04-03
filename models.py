import json
from dataclasses import dataclass, field
from typing import List

@dataclass
class ValidationResult:
    file_name: str
    output_path: str | None
    status: str = "VALID"
    score: int = 100
    reasons: List[str] = field(default_factory=list)

    def to_dict(self) -> dict:
        return {
            "status": self.status,
            "file_name": self.file_name,
            "output_path": self.output_path,
            "score": self.score,
            "reasons": self.reasons,
        }

    def to_json(self) -> str:
        return json.dumps(self.to_dict(), indent=2)