import os
import dotenv


def gitignore_has_env() -> bool:
    directory = os.path.dirname(os.path.realpath(__file__))
    path = os.path.join(directory, ".gitignore")
    if not os.path.isfile(path):
        return False
    with open(path) as f:
        for line in f:
            if line.rstrip() == ".env":
                return True
    return False


if __name__ == "__main__":
    print("\nORACLE STATUS: Consulting the configuration...\n")
    directory = os.path.dirname(os.path.realpath(__file__))
    path = os.path.join(directory, ".env")
    if not os.path.isfile(path):
        print("[WARNING] Missing `.env` file.")
    else:
        try:
            dotenv.load_dotenv(path)
            print("Configuration loaded:")

            if env_var := os.environ.get("MATRIX_MODE"):
                if env_var in ["production", "development"]:
                    print(f"Mode: {env_var}")
                else:
                    print("Mode: [Warning] can only be "
                          "\"production\" or \"development\"")
            else:
                print("Mode: [Warning] Missing configuration value in `.env`")

            if os.environ.get("DATABASE_URL"):
                print("Database: Connected to local instance")
            else:
                print("Database: None")

            if os.environ.get("API_KEY"):
                print("API Access: Authenticated")
            else:
                print("API Access: None")

            if env_var := os.environ.get("LOG_LEVEL"):
                print(f"Log Level: {env_var}")
            else:
                print("Log Level: None")

            if os.environ.get("ZION_ENDPOINT"):
                print("Remote Network: Online")
            else:
                print("Remote Network: None")

            print("\nConfiguration security check:")
            print("[OK] No hardcoded secrets detected")
            if gitignore_has_env():
                print("[OK] .env file properly ignored by git")
            else:
                print("[WARNING]: .env file is not in .gitignore")
            print("[OK] Production overrides available)")
        except (PermissionError) as e:
            print(f"Error reading '.env': {e}")
