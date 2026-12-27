def validate_ingredients(ingredients: str) -> str:
    from .light_spellbook import light_spell_allowed_ingredients
    list_valid_words: list[str] = light_spell_allowed_ingredients()

    # Make it into a string of chars keeping only lowercase alphabetical
    #
    # chars = []
    # for i in ingredients.lower():
    #     if i.isalpha():
    #         chars.append(i)
    #     else:
    #         chars.append(" ")
    #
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