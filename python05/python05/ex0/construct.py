import sys
import os
import site

# sys.prefix is current, sys.base_prefix is system
if __name__ == "__main__":
    if sys.prefix == sys.base_prefix:
        print("\nLABORATORY STATUS: You are working in the open")
        final = os.path.dirname(sys.executable)
        # final = os.path.join(os.path.dirname(sys.executable), "python")
        print(f"\nCurrent Python: {final}")
        print("Virtual Environment: None detected")
        print("\nWARNING: You are in the global environment!")
        print("Every reagent you install here leaks into the whole system.\n")
        print("To seal the laboratory, run:")
        print("python3 -m venv lab_env")
        print("source lab_env/bin/activate # On Unix")
        print("lab_env\\Scripts\\activate # On Windows\n")
        print("Then run this program again.")
    else:
        print("\nLABORATORY STATUS: The laboratory is sealed")
        final = os.path.join(os.path.dirname(sys.executable), "python")
        print(f"\nCurrent Python: {final}")
        print(f"Virtual Environment: {sys.prefix.split(os.sep)[-1]}")
        print(f"Environment Path: {sys.prefix}")
        print("\nSUCCESS: You are working in an isolated environment!")
        print("Safe to install reagents without affecting the "
              "global system.\n")
        print("Reagent installation path:")
        site_packages = None
        for path in site.getsitepackages():
            if path.endswith("site-packages"):
                site_packages = path
                break
        print(site_packages)
