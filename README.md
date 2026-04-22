# Image Quality Validator (C++)

Image Quality Validator sekarang sudah diimplementasikan penuh menggunakan C++ dan dibuild dengan CMake.

Tool ini melakukan validasi kualitas foto drone dan mengembalikan JSON output:
- `status`: `VALID` / `INVALID`
- `file_name`
- `output_path`
- `score`: `0-100`
- `reasons`: daftar alasan invalid

## Project Structure

```text
image-quality-validator/
|-- CMakeLists.txt
|-- config.yaml
|-- include/
|   `-- iqv/
|       |-- config.h
|       |-- consistency.h
|       |-- file_handler.h
|       |-- metadata.h
|       |-- models.h
|       |-- scorer.h
|       |-- validator.h
|       `-- validators.h
|-- src/
|   |-- config.cpp
|   |-- consistency.cpp
|   |-- file_handler.cpp
|   |-- main.cpp
|   |-- metadata.cpp
|   |-- models.cpp
|   |-- scorer.cpp
|   |-- validator.cpp
|   `-- validators.cpp
|-- data/
|-- invalid_images/
`-- valid_images/
```

## Install Dependencies (Windows)

Dependency yang dibutuhkan:
- OpenCV
- Exiv2
- yaml-cpp

### Menggunakan vcpkg

1. Install vcpkg (jika belum)

```powershell
git clone https://github.com/microsoft/vcpkg C:\vcpkg
C:\vcpkg\bootstrap-vcpkg.bat
```

2. Install libraries

```powershell
C:\vcpkg\vcpkg.exe install opencv4 exiv2 yaml-cpp --triplet x64-windows
```

3. Configure project with vcpkg toolchain

```powershell
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake -DVCPKG_TARGET_TRIPLET=x64-windows
cmake --build build --config Release
```

### If OpenCV Not Found

Jika masih muncul error OpenCVConfig.cmake not found, set CMAKE_PREFIX_PATH atau OpenCV_DIR ke folder instalasi OpenCV.
Contoh:

```powershell
cmake -S . -B build -DCMAKE_PREFIX_PATH="C:/path/to/opencv/build;C:/path/to/exiv2;C:/path/to/yaml-cpp"
```

Penting untuk vcpkg:
- Jangan arahkan CMAKE_PREFIX_PATH ke C:/vcpkg/packages/... karena itu tidak selalu membawa dependency transitif (contoh: Protobuf dari OpenCV).
- Gunakan CMAKE_TOOLCHAIN_FILE dari vcpkg sebagai cara utama agar semua dependency transitif otomatis ter-resolve.

## Build (CMake)

```powershell
cmake -S . -B build
cmake --build build --config Release
```

Catatan:
- Jika pakai vcpkg atau Conan, gunakan command configure dari section install dependencies di atas.

## Usage

```powershell
.\build\Release\image-quality-validator "C:\path\to\image.jpg"
```

Optional config path:

```powershell
.\build\Release\image-quality-validator "C:\path\to\image.jpg" --config "C:\path\to\config.yaml"
```

## Validation Scope

Validator yang dijalankan:
- Exposure
- ISO
- Shutter Speed
- White Balance
- Brightness + Histogram
- Sharpness (Laplacian variance)
- Noise Level (channel standard deviation)

`consistency` validator tetap tersedia untuk batch analysis, tapi belum dipanggil pada single-image flow.

## Output Example

```json
{
  "status": "INVALID",
  "file_name": "DJI_20260326162909_0031_D.jpeg",
  "output_path": "invalid_images/DJI_20260326162909_0031_D.jpeg",
  "score": 62,
  "reasons": [
    "ISO too high",
    "Image too dark",
    "Motion blur detected"
  ]
}
```

## Exit Code

- `0` jika `VALID`
- `1` jika `INVALID`
- `2` jika argument CLI tidak valid
