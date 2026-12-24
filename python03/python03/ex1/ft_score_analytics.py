import sys

if __name__ == "__main__":
    print("=== Player Score Analytics ===")
    scores: list[int] = []
    for i in sys.argv[1:]:
        try:
            scores = scores + [int(i)]
        except ValueError:
            print(f"Invalid parameter: '{i}'")
    if not scores:
        print("No scores provided. Usage: "
              "python3 ft_score_analytics.py <score1> <score2> ...")
    else:
        print(f"Scores processed: {len(scores)}")
        print(f"Total players: {len(scores)}")
        print(f"Total score: {sum(scores)}")
        print(f"Average score: {sum(scores) / len(scores)}")
        print(f"High score: {max(scores)}")
        print(f"Low score: {min(scores)}")
        print(f"Score range: {max(scores) - min(scores)}")
