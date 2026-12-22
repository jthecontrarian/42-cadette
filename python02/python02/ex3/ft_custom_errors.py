class GardenError(Exception):
    def __init__(self, message: str = "Unknown garden error") -> None:
        super().__init__(message)


class PlantError(GardenError):
    def __init__(self, message: str = "Unknown plant error") -> None:
        super().__init__(message)


class WaterError(GardenError):
    def __init__(self, message: str = "Unknown water error") -> None:
        super().__init__(message)


def garden_operations(operation_number: int) -> None:
    if operation_number == 0:
        raise PlantError("The tomato plant is wilting!")
    elif operation_number == 1:
        raise WaterError("Not enough water in the tank!")
    else:
        return


def test_error_types() -> None:
    print("Testing PlantError...")
    try:
        garden_operations(0)
    except PlantError as e:
        print(f"Caught PlantError: {e}\n")

    print("Testing WaterError...")
    try:
        garden_operations(1)
    except WaterError as e:
        print(f"Caught WaterError: {e}\n")

    print("Testing catching all garden errors...")
    try:
        garden_operations(0)
    except GardenError as e:
        print(f"Caught GardenError: {e}")
    try:
        garden_operations(1)
    except GardenError as e:
        print(f"Caught GardenError: {e}\n")


if __name__ == "__main__":
    print("=== Custom Garden Errors Demo ===")
    test_error_types()
    print("All custom error types work correctly!")
