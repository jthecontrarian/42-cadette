import random


if __name__ == "__main__":
    print("=== Game Data Alchemist ===\n")
    players: list[str] = ["Alice", "bob", "Charlie", "dylan", "Emma",
                          "Gregory", "john", "kevin", "Liam"]
    print(f"Initial list of players: {players}")
    all_capitalized: list[str] = [i.capitalize() for i in players]
    print(f"New list with all names capitalized: {all_capitalized}")
    capitalized_only: list[str] = [i for i in players if i.capitalize() == i]
    print(f"New list of capitalized names only: {capitalized_only}\n")
    score: dict[str, int] = {
        k: random.randint(0, 1000) for k in all_capitalized}
    print(f"Score dict: {score}")
    average: float = round(sum(score.values()) / len(score.values()), 2)
    print(f"Score average is {average}")
    top_score: dict[str, int] = {
        k: score[k] for k in score if score[k] > average}
    print(f"High scores: {top_score}")
