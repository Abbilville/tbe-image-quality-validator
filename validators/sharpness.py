import cv2
from config import CONFIG

def validate_sharpness(image_path: str) -> tuple[bool, str | None]:
    """
    Validasi ketajaman gambar menggunakan Laplacian variance.
    Semakin tinggi variance = semakin tajam gambarnya.
    Return: (is_valid, reason)
    """
    image = cv2.imread(image_path)
    if image is None:
        return False, "Failed to read image file"

    gray = cv2.cvtColor(image, cv2.COLOR_BGR2GRAY)

    # Laplacian mengukur perubahan intensitas antar pixel (edge detection)
    # Gambar blur = perubahan halus = variance rendah
    # Gambar tajam = perubahan tajam = variance tinggi
    laplacian_variance = cv2.Laplacian(gray, cv2.CV_64F).var()

    min_laplacian = CONFIG["sharpness"]["min_laplacian"]

    if laplacian_variance < min_laplacian:
        return False, f"Motion blur detected (sharpness score: {laplacian_variance:.1f}, min: {min_laplacian})"

    return True, None