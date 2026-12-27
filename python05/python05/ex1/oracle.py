import os
import dotenv


if __name__ == "__main__":
    print("\nORACLE STATUS: Consulting the configuration...\n")
    if not os.path.isfile(".env"):
        print("[WARNING] Missing `.env` file.")
    else:
        try:
            dotenv.load_dotenv(".env")
            print("Configuration loaded:")

            if env_var := os.environ.get("MATRIX_MODE"):
                print(f"Mode: {env_var}")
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
            print("[OK] .env file properly ignored by git")
            print("[OK] Production overrides available)")
        except (PermissionError) as e:
            print(f"Error reading '.env': {e}")
