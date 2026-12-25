import sys


def fill_inv(argv: list[str], inv: dict[str, int]) -> None:
    for i in argv:
        try:
            data = i.split(":")
            data[1]
        except IndexError:
            print(f"Error - invalid parameter '{i}'")
            continue
        if data[0] in inv:
            print(f"Redundant item '{data[0]}' - discarding")
            continue
        try:
            inv[data[0]] = int(data[1])
        except ValueError as e:
            print(f"Quantity error for '{data[0]}': {e}")


def print_stats(inv: dict[str, int]) -> None:
    print(f"Got inventory: {inv}")
    keys = list(inv.keys())
    values = inv.values()
    print(f"Item list: {keys}")
    sum_values = sum(values)
    print(f"Total quantity of the {len(keys)} items: {sum(values)}")
    if inv == {}:
        return
    for i in inv:
        print(f"Item {i} represents {round(inv[i] / sum_values * 100, 1)}%")

    key_max = keys[0]
    for i in inv:
        if inv[i] > inv[key_max]:
            key_max = i
    print(f"Item most abundant: {key_max} with quantity {inv[key_max]}")

    key_min = keys[0]
    for i in inv:
        if inv[i] < inv[key_min]:
            key_min = i
    print(f"Item least abundant: {key_min} with quantity {inv[key_min]}")


if __name__ == "__main__":
    print("=== Inventory System Analysis ===")
    inv: dict[str, int] = {}
    fill_inv(sys.argv[1:], inv)
    print_stats(inv)
    inv.update({"magic_item": 1})
    print(f"Updated inventory: {inv}")
