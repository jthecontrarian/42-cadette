import importlib

# Alternatively you may just run `pip install -r requirements.txt` or
# `pip install poetry && poetry install`
if __name__ == "__main__":
    print("\nREAGENT STATUS: Loading reagents...\n")
    print("Checking dependencies:")
    all_installed = True
    modules = [["pandas", "3.1.2", "Data manipulation"],
               ["numpy", "2.4.6", "numerical computation"]]
    for module in modules:
        try:
            version = importlib.import_module(module[0]).__version__
            print(f"[OK] {module[0]} {version} - {module[2]} ready")
        except ImportError:
            all_installed = False
            print(f"[MISSING] {module[0]} ({module[1]}) - {module[2]} missing")
            print(f"  pip:    `pip install {module[0]}`")
            print(f"  Poetry: `poetry add {module[0]}` then `poetry install`")
    print("\npip vs Poetry:")
    print("  requirements.txt declares what to install; "
          "pip resolves it at install time.")
    print("  pyproject.toml declares the same constraints, "
          "and Poetry pins the resolved")
    print("  versions in poetry.lock so every install is identical.")
    if all_installed:
        print("All reagents present and accounted for.")
    else:
        print("Some reagents are missing. Install them with a command above. "
              "If Poetry is not installed, run `pip install poetry`.")
