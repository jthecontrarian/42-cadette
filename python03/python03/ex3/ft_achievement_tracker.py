import random


def gen_player_achievements() -> set[str]:
    all_achievements = {"Crafting Genius",
                        "Strategist",
                        "World Savior",
                        "Speed Runner",
                        "Survivor",
                        "Master Explorer",
                        "Treasure Hunter",
                        "Unstoppable",
                        "First Steps",
                        "Collector Supreme",
                        "Untouchable",
                        "Sharp Mind",
                        "Boss Slayer"}
    return set(random.sample(tuple(all_achievements),
                             k=random.randint(5, len(all_achievements) - 5)))


if __name__ == "__main__":
    print("=== Achievement Tracker System ===\n")
    player1 = gen_player_achievements()
    player2 = gen_player_achievements()
    player3 = gen_player_achievements()
    player4 = gen_player_achievements()
    print(f"Player Alice: {player1}")
    print(f"Player Bob: {player2}")
    print(f"Player Charlie: {player3}")
    print(f"Player Dylan: {player4}")

    all_union = player1 | player2 | player3 | player4
    print(f"\nAll distinct achievements: {all_union}")

    all_intersection = player1 & player2 & player3 & player4
    print(f"\nCommon achievements: {all_intersection}")

    print(f"\nOnly Alice has: {player1 - player2 - player3 - player4}")
    print(f"Only Bob has: {player2 - player1 - player3 - player4}")
    print(f"Only Charlie has: {player3 - player1 - player2 - player4}")
    print(f"Only Dylan has: {player4 - player1 - player2 - player3}")

    print(f"\nAlice is missing: {all_union - player1}")
    print(f"Bob is missing: {all_union - player2}")
    print(f"Charlie is missing: {all_union - player3}")
    print(f"Dylan is missing: {all_union - player4}")
