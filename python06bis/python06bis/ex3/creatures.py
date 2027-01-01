from abc import ABC, abstractmethod


class Creature(ABC):
    def __init__(self, name: str, entity_type: str) -> None:
        self._name: str = name
        self._entity_type: str = entity_type

    @abstractmethod
    def attack(self) -> None:
        pass

    def describe(self) -> None:
        print(f"{self._name} is a {self._entity_type} type Creature")


class Flameling(Creature):

    def __init__(self) -> None:
        super().__init__("Flameling", "Fire")

    def attack(self) -> None:
        print("Flameling uses Ember!")


class Pyrodon(Creature):

    def __init__(self) -> None:
        super().__init__("Pyrodon", "Fire/Flying")

    def attack(self) -> None:
        print("Pyrodon uses Flamethrower!")


class TransformCapability(ABC):

    def __init__(self) -> None:
        self._transformed: bool = False

    @abstractmethod
    def transform(self) -> None:
        pass

    @abstractmethod
    def revert(self) -> None:
        pass


class Shiftling(Creature, TransformCapability):

    def __init__(self) -> None:
        Creature.__init__(self, "Shiftling", "Normal")
        TransformCapability.__init__(self)

    def attack(self) -> None:
        if self._transformed:
            print("Shiftling performs a boosted strike!")
        else:
            print("Shiftling attacks normally.")

    def transform(self) -> None:
        self._transformed = True
        print("Shiftling shifts into a sharper form!")

    def revert(self) -> None:
        self._transformed = False
        print("Shiftling returns to normal.")


class Morphagon(Creature, TransformCapability):

    def __init__(self) -> None:
        Creature.__init__(self, "Morphagon", "Normal/Dragon")
        TransformCapability.__init__(self)

    def attack(self) -> None:
        if self._transformed:
            print("Morphagon unleashes a devastating morph strike!")
        else:
            print("Morphagon attacks normally.")

    def transform(self) -> None:
        self._transformed = True
        print("Morphagon morphs into a dragonic battle form!")

    def revert(self) -> None:
        self._transformed = False
        print("Morphagon stabilizes its form.")


class CreatureFactory(ABC):

    @abstractmethod
    def create_base(self) -> Creature:
        pass

    @abstractmethod
    def create_evolved(self) -> Creature:
        pass


class FlameFactory(CreatureFactory):

    def create_base(self) -> Flameling:
        return Flameling()

    def create_evolved(self) -> Pyrodon:
        return Pyrodon()


class TransformCreatureFactory(CreatureFactory):

    def create_base(self) -> Shiftling:
        return Shiftling()

    def create_evolved(self) -> Morphagon:
        return Morphagon()
