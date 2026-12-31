from enum import Enum
from pydantic import BaseModel, Field, ValidationError, model_validator
from datetime import datetime
from typing import Self


class RankEnum(str, Enum):
    cadet = "cadet"
    officer = "officer"
    lieutenant = "lieutenant"
    captain = "captain"
    commander = "commander"


class CrewMember(BaseModel):
    member_id: str = Field(min_length=3, max_length=10)
    name: str = Field(min_length=2, max_length=50)
    rank: RankEnum
    age: int = Field(ge=18, le=80)
    specialization: str = Field(min_length=3, max_length=30)
    years_experience: int = Field(ge=0, le=50)
    is_active: bool = True


class SpaceMission(BaseModel):
    mission_id: str = Field(min_length=5, max_length=15)
    mission_name: str = Field(min_length=3, max_length=100)
    destination: str = Field(min_length=3, max_length=50)
    launch_date: datetime
    duration_days: int = Field(ge=1, le=3650)
    crew: list[CrewMember] = Field(min_length=1, max_length=12)
    mission_status: str = "planned"
    budget_millions: float = Field(ge=1.0, le=10000.0)

    @model_validator(mode='after')
    def check_mission_id(self) -> Self:
        if self.mission_id[0:1] != "M":
            raise ValueError("Mission ID must start with \"M\"")
        return self

    @model_validator(mode='after')
    def check_crew_leader(self) -> Self:
        if not any(i.rank in (RankEnum.commander, RankEnum.captain)
                   for i in self.crew):
            raise ValueError("Mission must have at "
                             "least one Commander or Captain")
        return self

    @model_validator(mode='after')
    def check_duration_days(self) -> Self:
        if self.duration_days > 365:
            experienced_num = 0
            for i in self.crew:
                if i.years_experience >= 5:
                    experienced_num += 1
            if experienced_num / len(self.crew) < 0.5:
                raise ValueError("Long missions (> 365 days) "
                                 "need 50% experienced crew (5+ years)")
        return self

    @model_validator(mode='after')
    def check_crew_active(self) -> Self:
        if not all(i.is_active for i in self.crew):
            raise ValueError("All crew members must be active")
        return self


def main() -> None:
    print("Space Mission Crew Validation")
    data = {
            'mission_id': 'M2024_TITAN',
            'mission_name': 'Solar Observatory Research Mission',
            'destination': 'Solar Observatory',
            'launch_date': '2024-03-30T00:00:00',
            'duration_days': 451,
            'crew': [
                {
                    'member_id': 'CM001',
                    'name': 'Sarah Williams',
                    'rank': 'captain',
                    'age': 43,
                    'specialization': 'Mission Command',
                    'years_experience': 19,
                    'is_active': True
                },
                {
                    'member_id': 'CM002',
                    'name': 'James Hernandez',
                    'rank': 'captain',
                    'age': 43,
                    'specialization': 'Pilot',
                    'years_experience': 30,
                    'is_active': True
                },
                {
                    'member_id': 'CM003',
                    'name': 'Anna Jones',
                    'rank': 'cadet',
                    'age': 35,
                    'specialization': 'Communications',
                    'years_experience': 15,
                    'is_active': True
                },
                {
                    'member_id': 'CM004',
                    'name': 'David Smith',
                    'rank': 'commander',
                    'age': 27,
                    'specialization': 'Security',
                    'years_experience': 15,
                    'is_active': True
                },
                {
                    'member_id': 'CM005',
                    'name': 'Maria Jones',
                    'rank': 'cadet',
                    'age': 55,
                    'specialization': 'Research',
                    'years_experience': 30,
                    'is_active': True
                }
            ],
            'mission_status': 'planned',
            'budget_millions': 2208.1
        }
    space_mission = SpaceMission.model_validate(data)
    print("========================================")
    print("Valid station created:")
    print(f"Mission: {space_mission.mission_name}")
    print(f"ID: {space_mission.mission_id}")
    print(f"Destination: {space_mission.destination}")
    print(f"Duration: {space_mission.duration_days} days")
    print(f"Budget: ${space_mission.budget_millions}M")
    print(f"Crew size: {len(space_mission.crew)}")
    print("Crew members:")
    for i in space_mission.crew:
        print(f"- {i.name} ({i.rank.name}) - {i.specialization}")
    print()

    print("========================================")
    print("Expected validation error:")
    data2 = {
                'mission_id': 'M2024_TITAN',
                'mission_name': 'Solar Observatory Research Mission',
                'destination': 'Solar Observatory',
                'launch_date': '2024-03-30T00:00:00',
                'duration_days': 451,
                'crew': [
                    {
                        'member_id': 'CM001',
                        'name': 'Sarah Williams',
                        'rank': 'cadet',
                        'age': 43,
                        'specialization': 'Mission Command',
                        'years_experience': 19,
                        'is_active': True
                    },
                    {
                        'member_id': 'CM002',
                        'name': 'James Hernandez',
                        'rank': 'cadet',
                        'age': 43,
                        'specialization': 'Pilot',
                        'years_experience': 30,
                        'is_active': True
                    },
                    {
                        'member_id': 'CM003',
                        'name': 'Anna Jones',
                        'rank': 'cadet',
                        'age': 35,
                        'specialization': 'Communications',
                        'years_experience': 15,
                        'is_active': True
                    },
                    {
                        'member_id': 'CM004',
                        'name': 'David Smith',
                        'rank': 'cadet',
                        'age': 27,
                        'specialization': 'Security',
                        'years_experience': 15,
                        'is_active': True
                    },
                    {
                        'member_id': 'CM005',
                        'name': 'Maria Jones',
                        'rank': 'cadet',
                        'age': 55,
                        'specialization': 'Research',
                        'years_experience': 30,
                        'is_active': True
                    }
                ],
                'mission_status': 'planned',
                'budget_millions': 2208.1
            }
    try:
        SpaceMission.model_validate(data2)
    except ValidationError as e:
        print(e.errors()[0]["msg"].replace("Value error, ", ""))


if __name__ == "__main__":
    main()
