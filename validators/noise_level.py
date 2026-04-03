import cv2
import numpy as np
from config import CONFIG

def validate_noise_level(image_path: str) -> tuple[bool, str | None]:
    """
    Estimasi noise level menggunakan standard deviation per channel.
    Noise tinggi = nilai pixel tidak konsisten = std dev tinggi.
    Return: (is_valid, reason)
    """
    image = cv2.imread(image_path)
    if image is None:
        return False, "Failed to read image file"

    # Pisahkan channel B, G, R
    channels = cv2.split(image)

    # Hitung std dev tiap channel lalu ambil rata-ratanya
    std_per_channel = [np.std(ch) for ch in channels]
    avg_std = np.mean(std_per_channel)

    max_std = CONFIG["noise"]["max_std"]

    if avg_std > max_std:
        return False, f"Noise level too high (noise score: {avg_std:.1f}, max: {max_std})"

    return True, None