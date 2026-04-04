from config import CONFIG

def validate_iso(iso: int | None) -> tuple[bool, str | None]:
    """
    Validasi nilai ISO.
    Return: (is_valid, reason)
    """
    if iso is None:
        return False, "ISO data not found in EXIF"

    if iso <= 0:
        return False, f"Invalid ISO value ({iso})"

    ideal_max = CONFIG["iso"]["ideal_max"]
    absolute_max = CONFIG["iso"]["absolute_max"]

    if iso > absolute_max:
        return False, f"ISO too high ({iso}, max allowed: {absolute_max})"

    if iso > ideal_max:
        return False, (
            f"ISO above ideal range ({iso}, ideal max: {ideal_max}, "
            f"absolute max: {absolute_max})"
        )

    return True, None
