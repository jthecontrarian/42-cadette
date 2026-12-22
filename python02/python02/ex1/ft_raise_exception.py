def input_temperature(temp_str: str) -> int:
    temp = int(temp_str)
    if temp < 0:
        raise ValueError(f"{temp}°C is too cold for plants (min 0°C)")
    elif temp > 40:
        raise ValueError(f"{temp}°C is too hot for plants (max 40°C)")
    else:
        return temp


def test_temperature() -> None:
    for i in ["25", "abc", "100", "-50"]:
        try:
            print(f"input data is '{i}'")
            print(f"Temperature is now {input_temperature(i)}°C\n")
        except ValueError as e:
            print(f"Caught input_temperature error: {e}\n")


if __name__ == "__main__":
    print("=== Garden Temperature Checker===\n")
    test_temperature()
    print("\nAll tests completed - program didn't crash!")
