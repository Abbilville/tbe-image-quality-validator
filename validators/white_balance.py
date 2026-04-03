from config import CONFIG

def validate_white_balance(white_balance_mode: int | None, color_temperature: int | None) -> tuple[bool, list[str]]:
    """
    Validasi white balance dari EXIF.
    Cek dua hal: mode harus manual, dan color temperature harus dalam range.
    Return: (is_valid, reasons)
    """
    reasons = []

    # Cek mode, 0 = Auto, 1 = Manual
    if white_balance_mode is None:
        reasons.append("White balance data not found in EXIF")
    elif white_balance_mode == 0:
        reasons.append("White balance is set to Auto (must be Manual for consistency)")

    # Cek color temperature jika tersedia
    if color_temperature is not None:
        min_k = CONFIG["white_balance"]["min_kelvin"]
        max_k = CONFIG["white_balance"]["max_kelvin"]

        if color_temperature < min_k:
            reasons.append(f"Color temperature too cool ({color_temperature}K, min: {min_k}K)")
        elif color_temperature > max_k:
            reasons.append(f"Color temperature too warm ({color_temperature}K, max: {max_k}K)")

    is_valid = len(reasons) == 0
    return is_valid, reasons