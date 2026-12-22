def helper(day: int) -> None:
    if day > 0:
        helper(day - 1)
        print(f"Day {day}")


def ft_count_harvest_recursive() -> None:
    day = int(input("Days until harvest: "))
    helper(day)
    print("Harvest time!")
