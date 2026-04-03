from config import CONFIG


def validate_exposure(exposure_compensation: float | None) -> tuple[bool, str | None]:
    """
    Validasi exposure compensation.
    Return: (is_valid, reason)
    """
    if exposure_compensation is None:
        return False, "Exposure compensation data not found in EXIF"

    min_ev = CONFIG["exposure"]["min"]
    max_ev = CONFIG["exposure"]["max"]

    if exposure_compensation < min_ev:
        return False, f"Image underexposed (EV: {exposure_compensation}, min: {min_ev})"

    if exposure_compensation > max_ev:
        return False, f"Image overexposed (EV: {exposure_compensation}, max: {max_ev})"

    return True, None