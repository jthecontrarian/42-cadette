def ft_seed_inventory(seed_type: str, quantity: int, unit: str) -> None:
    if unit == "packets":
        units_text = f"{quantity} packets available"
    elif unit == "grams":
        units_text = f"{quantity} grams total"
    elif unit == "area":
        units_text = f"covers {quantity} square meters"
    else:
        print("Unknown unit type")
        return
    print(f"{seed_type.capitalize()} seeds: {units_text}")
