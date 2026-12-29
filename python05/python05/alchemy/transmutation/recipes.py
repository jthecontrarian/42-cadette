from elements import create_fire  # Absolute
from ..elements import create_air  # Relative
from ..potions import strength_potion  # Relative


def lead_to_gold() -> str:
    return ("Recipe transmuting Lead to Gold: "
            f"brew '{create_air()}' and {strength_potion()} "
            f"mixed with '{create_fire()}'")
