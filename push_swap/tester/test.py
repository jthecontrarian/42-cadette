import  subprocess
import  shlex

difficulties = ["--adaptive"]

"""
    Tests
        Verify each difficulty

    Verify that adaptive passes the performance requirements
    100n < 2000
            
    500n < 12000

    disorder < 0.2
        simple
    0.2 <= disorder < 0.5
        medium
    disorder >= 0.5
        complex

    Function
        Generate a list that contains N numbers
        Then arrange it to X disorder
    
"""
import random


def compute_disorder(a):
    n = len(a)
    total_pairs = n * (n - 1) // 2
    if total_pairs == 0:
        return 0.0
    mistakes = sum(a[i] > a[j] for i in range(n) for j in range(i + 1, n))
    return mistakes / total_pairs


def generate_numbers(n, disorder):
    """Return a string of n random, distinct numbers with the given disorder (0 to 1)."""
    if n < 0:
        raise ValueError("n must be non-negative")
    if not 0 <= disorder <= 1:
        raise ValueError("disorder must be between 0 and 1")

    # Distinct random numbers in random order
    nums = random.sample(range(1, 10 * n + 1), n)

    total_pairs = n * (n - 1) // 2
    target = round(disorder * total_pairs)
    mistakes = round(compute_disorder(nums) * total_pairs)

    # Swapping two neighbours changes the mistake count by exactly 1,
    # so make random neighbour swaps until the target is reached.
    while mistakes != target:
        i = random.randrange(n - 1)
        if mistakes > target and nums[i] > nums[i + 1]:
            nums[i], nums[i + 1] = nums[i + 1], nums[i]
            mistakes -= 1
        elif mistakes < target and nums[i] < nums[i + 1]:
            nums[i], nums[i + 1] = nums[i + 1], nums[i]
            mistakes += 1

    return " ".join(map(str, nums))

"""
    Results

    diff: [
    [disorder, ops, checker_result]
    ]

"""

stats = []

for diff in difficulties:
    for n in [100, 500]:
        for disorder in range(0, 100):
            print(f"Testing {diff} {n} elements arranged in {disorder}%")
            args = generate_numbers(n, disorder / 100)
            p1 = subprocess.run(["../push_swap/push_swap", diff, "--bench", args], capture_output=True, text=True, check=True)
            p2 = subprocess.run(["./checker_linux", args], input=p1.stdout, capture_output=True, text=True)
            # print(shlex.join(p1.args))
            # print("--- push_swap stdout ---")
            # print(p1.stdout)
            # print("--- push_swap stderr ---")
            # print(p1.stderr)
            # # print(shlex.join(p2.args))
            # print("--- checker stdout ---")
            # print(p2.stdout)
            # print("--- checker stderr ---")
            # print(p2.stderr)

            split = p1.stderr.split()
            disorder_index = split.index("disorder:") + 1
            totalops_index = split.index("total_ops:") + 1

            stats.append({
                "elements": n,
                "disorder": split[disorder_index],
                "total_ops": split[totalops_index],
                "OK": p2.stdout,
                "ERROR": p2.stderr
            })

for s in stats:
    print(s)
