def secure_archive(filename: str, action: str = "r", content: str = ""
                   ) -> tuple[bool, str]:
    if action == "r":
        try:
            with open(filename, "r") as f:
                return (True, f.read())
        except (FileNotFoundError, PermissionError) as e:
            return (False, f"{e}")
    elif action == "w":
        try:
            with open(filename, "w") as f:
                f.write(content)
                return (True, "Content successfully written to file")
        except PermissionError as e:
            return (False, f"{e}")
    else:
        return (False, f"Action '{action}' not recognized: "
                "Use 'r' for read or 'w' for write only.")


if __name__ == "__main__":
    print("=== Cyber Archives Security ===")

    print("\nUsing 'secure_archive' to read from a nonexistent file:")
    print(secure_archive("/not/existing/file", "r"))

    print("\nUsing 'secure_archive' to read from an inaccessible file:")
    print(secure_archive("etc/master.passwd", "r"))

    print("\nUsing 'secure_archive' to read from a regular file:")
    print(secure_archive("foo.txt", "r"))

    print("\nUsing 'secure_archive' to write previous content to a new file:")
    print(secure_archive("bar.txt", "w", secure_archive("foo.txt", "r")[1]))
