from abc import ABC, abstractmethod
from ex3.creatures import Creature, TransformCapability


class InvalidStrategyException(Exception):
    pass


class BattleStrategy(ABC):

    @abstractmethod
    def is_valid(self, entity: Creature) -> bool:
        pass

    @abstractmethod
    def act(self, entity: Creature) -> None:
        pass


class NormalStrategy(BattleStrategy):

    def is_valid(self, entity: Creature) -> bool:
        return isinstance(entity, Creature)

    def act(self, entity: Creature) -> None:
        if not self.is_valid(entity):
            raise InvalidStrategyException(
                f"Invalid Creature '{type(entity).__name__}' "
                "for normal strategy")
        else:
            entity.attack()


class AggressiveStrategy(BattleStrategy):

    def is_valid(self, entity: Creature) -> bool:
        return (isinstance(entity, TransformCapability)
                and isinstance(entity, Creature))

    def act(self, entity: Creature) -> None:
        if not (self.is_valid(entity)
                and isinstance(entity, TransformCapability)):
            raise InvalidStrategyException(
                f"Invalid Creature '{type(entity).__name__}' "
                "for aggressive strategy")
        else:
            entity.transform()
            entity.attack()
            entity.revert()
