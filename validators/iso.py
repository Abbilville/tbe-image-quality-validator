from config import CONFIG

def validate_iso(iso: int | None) -> tuple[bool, str | None]:
    """
    Validasi nilai ISO.
    Return: (is_valid, reason)
    """
    if iso is None:
        return False, "ISO data not found in EXIF"

    absolute_max = CONFIG["iso"]["absolute_max"]

    if iso > absolute_max:
        return False, f"ISO too high ({iso}, max allowed: {absolute_max})"

    return True, None