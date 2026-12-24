import sys

if __name__ == "__main__":
    print("=== Command Quest ===")
    print(f"Program name: {sys.argv[0]}")
    num_arg: int = len(sys.argv)
    if num_arg == 1:
        print("No arguments provided!")
    elif num_arg > 1:
        print(f"Arguments received: {num_arg - 1}")
        i = 1
        for arg in sys.argv[1:]:
            print(f"Argument {i}: {arg}")
            i += 1
    print(f"Total arguments: {num_arg}")
