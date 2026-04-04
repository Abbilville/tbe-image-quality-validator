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
    histogram = cv2.calcHist([gray], [0], None, [256], [0, 256]).flatten()
    total_pixels = gray.size

    min_mean = CONFIG["brightness"]["min_mean"]
    max_mean = CONFIG["brightness"]["max_mean"]
    dark_threshold = CONFIG["brightness"]["histogram_dark_threshold"]
    bright_threshold = CONFIG["brightness"]["histogram_bright_threshold"]
    max_dark_ratio = CONFIG["brightness"]["max_dark_ratio"]
    max_bright_ratio = CONFIG["brightness"]["max_bright_ratio"]

    reasons = []

    if mean_brightness < min_mean:
        reasons.append(f"Image too dark (brightness: {mean_brightness:.1f}, min: {min_mean})")

    if mean_brightness > max_mean:
        reasons.append(f"Image too bright (brightness: {mean_brightness:.1f}, max: {max_mean})")

    dark_ratio = float(histogram[: dark_threshold + 1].sum() / total_pixels)
    bright_ratio = float(histogram[bright_threshold:].sum() / total_pixels)

    if dark_ratio > max_dark_ratio:
        reasons.append(
            "Histogram skewed too far left "
            f"(dark pixel ratio: {dark_ratio:.1%}, max: {max_dark_ratio:.1%})"
        )

    if bright_ratio > max_bright_ratio:
        reasons.append(
            "Histogram skewed too far right "
            f"(bright pixel ratio: {bright_ratio:.1%}, max: {max_bright_ratio:.1%})"
        )

    is_valid = len(reasons) == 0
    return is_valid, reasons
