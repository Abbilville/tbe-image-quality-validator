# Image Quality Validator (Drone Imagery)

Image Quality Validator adalah quality gate untuk memastikan gambar drone konsisten dan layak dipakai sebagai input AI.

Project ini memvalidasi input suatu gambar, kemudian mengembalikan output JSON terstruktur:
- status: `VALID` / `INVALID`
- nama file
- output path hasil copy file
- score: `0-100`
- invalid reasons (jika ada)

## Scope (Untuk Sekarang)

- Single image validation mode
- Metadata checks (EXIF-based)
- Visual checks (brightness, sharpness, noise)
- File routing by status:
	- `VALID`   -> `./valid_images/`
	- `INVALID` -> `./invalid_images/`

## Project Structure

```text
image-quality-validator/
|-- main.py
|-- validator.py
|-- config.py
|-- config.yaml
|-- models.py
|-- utils/
|   |-- __init__.py
|   |-- metadata.py
|   |-- scorer.py
|   |-- file_handler.py
|-- validators/
|   |-- __init__.py
|   |-- exposure.py
|   |-- iso.py
|   |-- shutter_speed.py
|   |-- white_balance.py
|   |-- brightness.py
|   |-- sharpness.py
|   |-- noise_level.py
|   |-- consistency.py
```

## Validation Parameters

Validator yang dijalankan:
- Exposure (Pencahayaan)
- ISO (Noise Control)
- Shutter Speed (Ketajaman) 
- White Balance (Konsistensi Warna)
- Brightness & Histogram
- Sharpness (Ketajaman Gambar)
- Noise Level
- Consistency

Catatan:
- `consistency.py` disiapkan untuk analisa antar gambar (batch), namun belum dipakai di mode single image.

## Installation

```bash
pip install -r requirements.txt
```

## Usage (Single Image)

```bash
python main.py path/to/image.jpg
```

Contoh Windows:

```powershell
python main.py "C:\data\drone\DJI_20260326162909_0031_D.jpeg"
```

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

## File Handling Rules

Sesuai requirement, sistem menggunakan `copy` (bukan `move`) agar file asli tetap aman.

Rules:
- Folder tujuan dibuat otomatis jika belum ada.
- Nama file dipertahankan.
- Jika file sudah ada, sistem menambahkan suffix otomatis:
	- `DJI_xxx_001.jpeg`
	- `DJI_xxx_001_1.jpeg`
	- `DJI_xxx_001_2.jpeg`

## Exit Code Behavior

CLI mengembalikan exit code berikut:
- `0` jika hasil akhir `VALID`
- `1` jika hasil akhir `INVALID`

## Configuration

Semua threshold dan bobot scoring diatur pada file `config.yaml`.

Dapat menyesuaikan:
- min/max exposure
- ideal/max ISO
- min shutter speed fraction
- white balance range
- brightness mean, histogram tail threshold, sharpness, noise threshold
- scoring weights per validator
