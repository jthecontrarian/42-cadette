def ft_seed_inventory(seed_type: str, quantity: int, unit: str) -> None:
    if unit == "packets":
        units_text = "packets available"
    elif unit == "grams":
        units_text = "grams total"
    elif unit == "area":
        units_text = "square meters"
    else:
        print("Unknown unit type")
        return
    print(f"{seed_type.capitalize()} seeds: {quantity} {units_text}")
