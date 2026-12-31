from enum import Enum
from pydantic import BaseModel, Field, ValidationError, model_validator
from datetime import datetime
from typing import Self


class ContactType(str, Enum):
    RADIO = "radio"
    VISUAL = "visual"
    PHYSICAL = "physical"
    TELEPATHIC = "telepathic"


class AlienContact(BaseModel):
    contact_id: str = Field(min_length=5, max_length=15)
    timestamp: str = datetime
    location: str = Field(min_length=3, max_length=100)
    contact_type: ContactType
    signal_strength: float = Field(ge=0.0, le=10.0)
    duration_minutes: int = Field(ge=1, le=1440)
    witness_count: int = Field(ge=1, le=100)
    message_received: str | None = Field(default=None, max_length=500)
    is_verified: bool = True

    @model_validator(mode='after')
    def check_contact_id(self) -> Self:
        if self.contact_id[0:2] != "AC":
            raise ValueError("Contact ID must start "
                             "with \"AC\" (Alien Contact)")
        return self

    @model_validator(mode='after')
    def check_phsyical_contact(self) -> Self:
        if self.contact_type == "physical" and not self.is_verified:
            raise ValueError("Physical contact reports must be verified")
        return self

    @model_validator(mode='after')
    def check_telepathic_contact(self) -> Self:
        if self.contact_type == "telepathic" and self.witness_count < 3:
            raise ValueError("Telepathic contact requires"
                             " at least 3 witnesses")
        return self

    @model_validator(mode='after')
    def check_signal(self) -> Self:
        if self.signal_strength > 7.0 and self.message_received is None:
            raise ValueError("Strong signals (> 7.0) "
                             "should include received messages")
        return self


def main() -> None:
    print("Alien Contact Log Validation")
    data = {
            'contact_id': 'AC_2050_001',
            'timestamp': '2050-12-31T00:00:00',
            'location': 'M87 Space Station',
            'contact_type': 'telepathic',
            'signal_strength': 9.6,
            'duration_minutes': 60,
            'witness_count': 10,
            'message_received': 'Greetings from M87',
            'is_verified': False
            }
    ac = AlienContact.model_validate(data)
    print("========================================")
    print("Valid station created:")
    print(f"ID: {ac.contact_id}")
    print(f"Type: {ac.contact_type}")
    print(f"Location: {ac.location}")
    print(f"Signal: {ac.signal_strength}/10")
    print(f"Duration: {ac.duration_minutes} minutes")
    print(f"Witnesses: {ac.witness_count}")
    print(f"Message: '{ac.message_received}'")
    print()

    print("========================================")
    print("Expected validation error:")
    data2 = {
            'contact_id': 'AC_2050_001',
            'timestamp': '2050-12-31T00:00:00',
            'location': 'M87 Space Station',
            'contact_type': 'telepathic',
            'signal_strength': 9.6,
            'duration_minutes': 60,
            'witness_count': 1,
            'message_received': 'Greetings from M87',
            'is_verified': False
            }
    try:
        AlienContact.model_validate(data2)
    except ValidationError as e:
        print(e.errors()[0]["msg"].replace("Value error, ", ""))


if __name__ == "__main__":
    main()
