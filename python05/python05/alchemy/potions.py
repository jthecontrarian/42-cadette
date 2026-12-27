import elements
from . import elements as elements2


def healing_potion() -> str:
    return ("Healing potion brewed with "
            f"'{elements2.create_earth()}' and '{elements2.create_air()}'")


def strength_potion() -> str:
    return ("Strength potion brewed with "
            f"'{elements.create_fire()}' and '{elements.create_water()}'")
