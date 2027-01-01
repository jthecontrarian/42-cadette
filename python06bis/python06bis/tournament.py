from ex3 import CreatureFactory, FlameFactory, TransformCreatureFactory
from ex4 import (BattleStrategy, NormalStrategy,
                 AggressiveStrategy, InvalidStrategyException)


def battle(opponents: list[tuple[CreatureFactory, BattleStrategy]]) -> None:

    for i in range(len(opponents)):
        for j in range(i + 1, len(opponents)):
            try:
                factory1, strategy1 = opponents[i]
                factory2, strategy2 = opponents[j]
                creature1 = factory1.create_base()
                creature2 = factory2.create_base()
                strategy_name_1 = type(strategy1
                                       ).__name__.replace("Strategy", "")
                strategy_name_2 = type(strategy2
                                       ).__name__.replace("Strategy", "")
                print(f" [ ({creature1._name}+{strategy_name_1}), "
                      f"({creature2._name}+{strategy_name_2}) ]")
                print("*** Tournament ***")
                print(f"{len(opponents)} opponents involved\n")
                print("* Battle *")
                creature1.describe()
                print(" vs.")
                creature2.describe()
                print(" now fight!")
                strategy1.act(creature1)
                strategy2.act(creature2)
                print()
            except InvalidStrategyException as e:
                print(f"Battle error, aborting tournament: {e}")


if __name__ == "__main__":
    normalstrategy = NormalStrategy()
    aggressivestrategy = AggressiveStrategy()
    flame_factory = FlameFactory()
    transform_creature_factory = TransformCreatureFactory()
    print("Tournament 0 (basic)")
    battle([(flame_factory, normalstrategy),
            (transform_creature_factory, aggressivestrategy)])
    print("Tournament 1 (error)")
    battle([(transform_creature_factory, aggressivestrategy),
            (flame_factory, aggressivestrategy)])
