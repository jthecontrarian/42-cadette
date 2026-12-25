import sys
import typing


def main(argv: list[str]) -> None:
    # reading data
    print("=== Cyber Archives Recovery ===")
    print(f"Accessing file '{argv[1]}'")
    try:
        f: typing.IO[str] = open(argv[1])
        data: str = f.read()
        f.close()
    except (FileNotFoundError, PermissionError) as e:
        print(f"[STDERR] Error opening file '{argv[1]}': {e}", file=sys.stderr)
        return
    print("---\n")
    print(data)
    print("\n---")
    print(f"File '{argv[1]}' closed.")

    # transforming data
    print("\nTransform data:")
    list_lines: list[str] = []
    for line in data.splitlines():
        list_lines.append(line + "#")
    new_data: str = "\n".join(list_lines)
    print("---\n")
    print(new_data)
    print("\n---")

    # saving file
    sys.stdout.write("Enter new file name (or empty): ")
    sys.stdout.flush()
    filename: str = sys.stdin.readline().strip()
    if filename == "":
        print("Not saving data.")
    else:
        print(f"Saving data to '{filename}'")
        try:
            with open(filename, "w") as f:
                f.write(new_data)
            print(f"Data saved in file '{filename}'")
        except PermissionError as e:
            print(f"[STDERR] Error opening file '{filename}': {e}",
                  file=sys.stderr)


if __name__ == "__main__":
    if len(sys.argv) != 2:
        print("Usage: ft_ancient_text.py <file>")
    else:
        main(sys.argv)
