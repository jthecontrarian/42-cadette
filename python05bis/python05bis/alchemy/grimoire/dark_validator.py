from .dark_spellbook import dark_spell_allowed_ingredients


def dark_validate_ingredients(ingredients: str) -> str:
    list_valid_words = dark_spell_allowed_ingredients()

    # Make it into a string of chars keeping only lowercase alphabetical
    chars = [char if char.isalpha() else " " for char in ingredients.lower()]

    # Make it into a cleaned list of words
    words = "".join(chars).split()

    # check for any valid word
    valid = False
    for i in words:
        if i in list_valid_words:
            valid = True

    # return result
    if valid:
        return f"{ingredients} - VALID"
    else:
        return f"{ingredients} - INVALID"
