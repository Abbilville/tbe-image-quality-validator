import os
import shutil

def _build_unique_destination(destination_dir: str, file_name: str) -> str:
    """
    Bangun path tujuan yang unik agar tidak overwrite.
    Contoh: image.jpeg -> image_1.jpeg jika file sudah ada.
    """
    base_name, extension = os.path.splitext(file_name)
    candidate = os.path.join(destination_dir, file_name)

    if not os.path.exists(candidate):
        return candidate

    counter = 1
    while True:
        candidate = os.path.join(destination_dir, f"{base_name}_{counter}{extension}")
        if not os.path.exists(candidate):
            return candidate
        counter += 1

def copy_image_safely(source_path: str, destination_dir: str) -> str:
    """
    Copy file gambar ke folder tujuan dengan membuat folder otomatis
    dan mencegah overwrite nama file.
    """
    os.makedirs(destination_dir, exist_ok=True)

    file_name = os.path.basename(source_path)
    destination_path = _build_unique_destination(destination_dir, file_name)
    shutil.copy2(source_path, destination_path)

    return destination_path
