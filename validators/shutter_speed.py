from config import CONFIG

def validate_shutter_speed(shutter_speed: float | None) -> tuple[bool, str | None]:
    """
    Validasi shutter speed.
    shutter_speed dalam detik, contoh: 1/500s = 0.002
    Return: (is_valid, reason)
    """
    if shutter_speed is None:
        return False, "Shutter speed data not found in EXIF"

    min_fraction = CONFIG["shutter_speed"]["min_fraction"]
    min_speed = 1 / min_fraction

    if shutter_speed > min_speed:
        # Semakin besar nilai detik = semakin lambat = lebih mudah blur
        actual_fraction = round(1 / shutter_speed)
        return False, f"Shutter speed too slow (1/{actual_fraction}s, minimum: 1/{min_fraction}s)"

    return True, None