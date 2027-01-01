from abc import ABC, abstractmethod
from ex3.creatures import Creature, TransformCapability

class BattleStrategy(ABC):

    def is_valid(self, entity: Creature) -> bool:
        pass

    def act(self, entity: Creature) -> None:
        pass


class NormalStrategy(BattleStrategy):

    def is_valid(self, entity: Creature) -> bool:
        return isinstance(entity, Creature)
    
    def act(self, entity: Creature) -> None:
        if not self.is_valid(entity):
            raise Exception(f"Invalid Creature '{type(entity).__name__}'"
                            "for normal strategy")
        else:
            entity.attack()


class AggressiveStrategy(BattleStrategy):

    def is_valid(self, entity: Creature) -> bool:
        return isinstance(entity, TransformCapability) and isinstance(entity, Creature)
    
    def act(self, entity: Creature) -> None:
        if not self.is_valid(entity):
            raise Exception(f"Invalid Creature '{type(entity).__name__}' "
                            "for aggressive strategy")
        else:
            entity.transform()
            entity.attack()
            entity.revert()
