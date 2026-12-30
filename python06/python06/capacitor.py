"""
capacitor.py (at the root) exercises the transform capability:
• Create the transform factory, then its base and its evolved entity.
• For each one: describe, attack, transform, attack again, revert.
Example:
"""
from ex3 import TransformCreatureFactory


if __name__ == "__main__":
    print("Testing Creature with transform capability")
    transformcreaturefactory = TransformCreatureFactory()

    print(" base:")
    shiftling = transformcreaturefactory.create_base()
    shiftling.describe()
    shiftling.attack()
    shiftling.transform()
    shiftling.attack()
    shiftling.revert()

    print(" evolved:")
    morphagon = transformcreaturefactory.create_evolved()
    morphagon.describe()
    morphagon.attack()
    morphagon.transform()
    morphagon.attack()
    morphagon.revert()
