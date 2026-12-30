from ex3 import CreatureFactory, FlameFactory, TransformCreatureFactory
from ex4 import BattleStrategy, NormalStrategy, AggressiveStrategy


def battle(opponents: list[tuple[CreatureFactory, BattleStrategy]]) -> None:
    print(" [ (Flameling+Normal), (Shiftling+Aggressive) ]")
    print(f"{opponents[0][0]}")
    # for i in opponents:
    #     factory = i[0]
    #     battle_strat = i[1]
        

#     print("*** Tournament ***")
#     print("2 opponents involved\n")
#     print("* Battle *")
#     flame_factory = FlameFactory()
#     flameling = flame_factory.create_base()
#     transform_creature_factory = TransformCreatureFactory()
#     shiftling = transform_creature_factory.create_base()
#     flameling.describe()
#     print(" vs.")
#     shiftling.describe()
#     print(" now fight!")
#     normalstrategy.act(flameling)
#     aggressivestrategy.act(shiftling)

if __name__ == "__main__":

    normalstrategy = NormalStrategy()
    aggressivestrategy = AggressiveStrategy()
    flame_factory = FlameFactory()
    transform_creature_factory = TransformCreatureFactory()
    
    print("Tournament 0 (basic)")
    battle([(flame_factory, normalstrategy),
            (transform_creature_factory, aggressivestrategy)])

    # print("Tournament 1 (error)")
    # battle([(transform_creature_factory, aggressivestrategy),
    #         (transform_creature_factory, aggressivestrategy)])


#     print("Tournament 0 (basic)")
#     print(" [ (Flameling+Normal), (Shiftling+Aggressive) ]")
#     print("*** Tournament ***")
#     print("2 opponents involved\n")
#     print("* Battle *")
#     flame_factory = FlameFactory()
#     flameling = flame_factory.create_base()
#     transform_creature_factory = TransformCreatureFactory()
#     shiftling = transform_creature_factory.create_base()
#     flameling.describe()
#     print(" vs.")
#     shiftling.describe()
#     print(" now fight!")
#     normalstrategy.act(flameling)
#     aggressivestrategy.act(shiftling)

#     print("\nTournament 1 (error)")    
#     print(" [ (Shiftling+Aggressive), (Flameling+Aggressive) ]")
#     print("*** Tournament ***")
#     print("2 opponents involved\n")
#     print("* Battle *")
    
    
    
    
"""
$> python3 tournament.py
Tournament 0 (basic)
[ (Flameling+Normal), (Shiftling+Aggressive) ]
*** Tournament ***
2 opponents involved
* Battle *
Flameling is a Fire type Creature
vs.
Shiftling is a Normal type Creature
now fight!
Flameling uses Ember!
Shiftling shifts into a sharper form!
Shiftling performs a boosted strike!
Shiftling returns to normal.
Tournament 1 (error)
[ (Shiftling+Aggressive), (Flameling+Aggressive) ]
*** Tournament ***
2 opponents involved
* Battle *
Shiftling is a Normal type Creature
vs.
Flameling is a Fire type Creature
now fight!
Shiftling shifts into a sharper form!
Shiftling performs a boosted strike!
Shiftling returns to normal.
Battle error, aborting tournament: Invalid Creature 'Flameling' for this aggressive strategy
"""
