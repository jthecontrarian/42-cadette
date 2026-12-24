import math


def get_player_pos() -> tuple[float, float, float]:
    while True:
        text = input("Enter new coordinates as floats in format 'x,y,z': ")
        try:
            x, y, z = text.split(",")
        except ValueError:
            print("Invalid syntax")
            continue
        r: tuple[float, ...] = ()
        try:
            for i in (x, y, z):
                r = r + (float(i.strip()),)
            return (r[0], r[1], r[2])
        except ValueError as e:
            print(f"Error on parameter '{i}': {e}")


def distance_from_origin(r1: tuple[float, float, float],
                         r2: tuple[float, float, float]) -> float:
    return round(math.sqrt((r1[0] - r2[0]) ** 2 +
                           (r1[1] - r2[1]) ** 2 +
                           (r1[2] - r2[2]) ** 2), 4)


if __name__ == "__main__":
    print("=== Game Coordinate System ===\n")
    print("Get a first set of coordinates")
    r: tuple[float, float, float] = get_player_pos()
    print(f"Got a first tuple: {r}")
    print(f"It includes: X={r[0]}, Y={r[1]}, Z={r[2]}")
    print(f"Distance to center: {distance_from_origin(r, (0, 0, 0))}\n")
    print("Get a second set of coordinates")
    r2: tuple[float, float, float] = get_player_pos()
    print("Distance between the 2 sets of coordinates:",
          f"{distance_from_origin(r, r2)}")
