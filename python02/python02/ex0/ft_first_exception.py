def input_temperature(temp_str: str) -> int:
    return int(temp_str)


def test_temperature() -> None:
    for i in ["25", "abc"]:
        try:
            print(f"input data is '{i}'")
            print(f"Temperature is now {input_temperature(i)}°C\n")
        except ValueError as e:
            print(f"Caught input_temperature error: {e}\n")


if __name__ == "__main__":
    print("=== Garden Temperature ===\n")
    test_temperature()
    print("\nAll tests completed - program didn't crash!")
