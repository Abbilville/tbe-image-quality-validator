import piexif
from typing import Optional

def load_exif(image_path: str) -> dict:
    """Baca raw EXIF dari file gambar."""
    try:
        exif_data = piexif.load(image_path)
        return exif_data
    except Exception:
        return {}

def get_iso(exif: dict) -> Optional[int]:
    """Ambil nilai ISO dari EXIF."""
    try:
        return exif["Exif"][piexif.ExifIFD.ISOSpeedRatings]
    except (KeyError, TypeError):
        return None

def get_shutter_speed(exif: dict) -> Optional[float]:
    """
    Ambil shutter speed dari EXIF.
    Nilai EXIF disimpan sebagai rasio (numerator, denominator).
    Contoh: (1, 500) → 0.002 detik (1/500s)
    """
    try:
        num, denom = exif["Exif"][piexif.ExifIFD.ExposureTime]
        if denom == 0:
            return None
        return num / denom
    except (KeyError, TypeError, ZeroDivisionError):
        return None

def get_exposure_compensation(exif: dict) -> Optional[float]:
    """
    Ambil exposure compensation dari EXIF.
    Nilai EXIF disimpan sebagai rasio (numerator, denominator).
    Contoh: (-1, 2) → -0.5 EV
    """
    try:
        num, denom = exif["Exif"][piexif.ExifIFD.ExposureBiasValue]
        if denom == 0:
            return None
        return num / denom
    except (KeyError, TypeError, ZeroDivisionError):
        return None

def get_white_balance_mode(exif: dict) -> Optional[int]:
    """
    Ambil mode white balance dari EXIF.
    0 = Auto, 1 = Manual
    """
    try:
        return exif["Exif"][piexif.ExifIFD.WhiteBalance]
    except (KeyError, TypeError):
        return None

def get_color_temperature(exif: dict) -> Optional[int]:
    """
    Ambil color temperature (Kelvin) dari EXIF.
    Tidak semua kamera menyimpan ini, bisa None.
    """
    try:
        return exif["Exif"][piexif.ExifIFD.LightSource]
    except (KeyError, TypeError):
        return None

def get_image_metadata(image_path: str) -> dict:
    """
    Entry point utama, kembalikan semua metadata dalam satu dict
    yang siap dipakai oleh para validator.
    """
    exif = load_exif(image_path)

    return {
        "iso": get_iso(exif),
        "shutter_speed": get_shutter_speed(exif),
        "exposure_compensation": get_exposure_compensation(exif),
        "white_balance_mode": get_white_balance_mode(exif),
        "color_temperature": get_color_temperature(exif),
    }