from elements import create_fire  # Absolute, from the folder the script is running
from ..elements import create_air  # Relative, from where this file is at
from ..potions import strength_potion  # Relative, from where this file is at


def lead_to_gold() -> str:
    return ("Recipe transmuting Lead to Gold: "
            f"brew '{create_air()}' and {strength_potion()} "
            f"mixed with '{create_fire()}'")
