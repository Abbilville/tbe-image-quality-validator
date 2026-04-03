import cv2
import numpy as np
from config import CONFIG

def validate_brightness(image_path: str) -> tuple[bool, list[str]]:
    """
    Validasi brightness berdasarkan histogram gambar.
    Menganalisa distribusi cahaya di seluruh pixel.
    Return: (is_valid, reasons)
    """
    image = cv2.imread(image_path)
    if image is None:
        return False, ["Failed to read image file"]

    # Konversi ke grayscale untuk analisa brightness
    gray = cv2.cvtColor(image, cv2.COLOR_BGR2GRAY)
    mean_brightness = np.mean(gray)

    min_mean = CONFIG["brightness"]["min_mean"]
    max_mean = CONFIG["brightness"]["max_mean"]

    reasons = []

    if mean_brightness < min_mean:
        reasons.append(f"Image too dark (brightness: {mean_brightness:.1f}, min: {min_mean})")

    if mean_brightness > max_mean:
        reasons.append(f"Image too bright (brightness: {mean_brightness:.1f}, max: {max_mean})")

    is_valid = len(reasons) == 0
    return is_valid, reasons