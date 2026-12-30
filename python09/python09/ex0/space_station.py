from pydantic import BaseModel, Field, ValidationError
from datetime import datetime


class SpaceStation(BaseModel):
    """
    Variables:
        station_id: String, 3-10 characters
        name: String, 1-50 characters
        crew_size: Integer, 1-20 people
        power_level: Float, 0.0-100.0 percent
        oxygen_level: Float, 0.0-100.0 percent
        last_maintenance: DateTime field
        is_operational: Boolean, defaults to True
        notes: Optional string, max 200 characters
    """
    station_id: str = Field(min_length=3, max_length=10)
    name: str = Field(min_length=1, max_length=50)
    crew_size: int = Field(ge=1, le=20)
    power_level: float = Field(ge=0.0, le=100.0)
    oxygen_level: float = Field(ge=0.0, le=100.0)
    last_maintenance: datetime
    is_operational: bool = True
    notes: str | None = Field(default=None, max_length=200)


def main() -> None:
    print("Space Station Data Validation")
    data = {
            'station_id': 'BHS001',
            'name': 'Sgr A* Station',
            'crew_size': 10,
            'power_level': 99.99,
            'oxygen_level': 50.00,
            'last_maintenance': '2100-01-01T00:00:00',
            'is_operational': True,
            'notes': "Too close to accretion disk"
            }
    station = SpaceStation.model_validate(data)
    print("========================================")
    print("Valid station created:")
    print(f"ID: {station.station_id}")
    print(f"Name: {station.name}")
    print(f"Crew: {station.crew_size} people")
    print(f"Power: {station.power_level}%")
    print(f"Oxygen: {station.oxygen_level}%")
    if station.is_operational:
        print("Status: Operational")
    else:
        print("Status: Not operational")
    print()

    print("========================================")
    print("Expected validation error:")
    data2 = {
            'station_id': 'BHS001',
            'name': 'Sgr A* Station',
            'crew_size': 100,
            'power_level': 99.99,
            'oxygen_level': 50.00,
            'last_maintenance': '2100-01-01T00:00:00',
            'is_operational': True,
            'notes': "Too close to accretion disk"
            }
    try:
        SpaceStation.model_validate(data2)
    except ValidationError as e:
        print(e.errors()[0]["msg"])


if __name__ == "__main__":
    main()
