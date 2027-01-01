from ex3 import FlameFactory, TransformCreatureFactory


if __name__ == "__main__":
    print("Testing factory")
    flamefactory = FlameFactory()
    flameling = flamefactory.create_base()
    pyrodon = flamefactory.create_evolved()
    flameling.describe()
    flameling.attack()
    pyrodon.describe()
    pyrodon.attack()

    print("Testing factory")
    transformcreaturefactory = TransformCreatureFactory()
    shiftling = transformcreaturefactory.create_base()
    morphagon = transformcreaturefactory.create_evolved()
    shiftling.describe()
    shiftling.attack()
    morphagon.describe()
    morphagon.attack()

    print("Testing battle")
    flameling.describe()
    print(" vs.")
    shiftling.describe()
    print(" fight!")
    flameling.attack()
    shiftling.attack()
