import numpy as np
from typing import List

# Threshold perubahan antar gambar yang masih ditoleransi
EXPOSURE_JUMP_THRESHOLD = 0.5      # EV
ISO_JUMP_THRESHOLD = 100           # nilai ISO
BRIGHTNESS_JUMP_THRESHOLD = 30.0   # nilai mean brightness (0-255)

def check_consistency(batch_metadata: List[dict]) -> dict[str, list[str]]:
    """
    Cek konsistensi parameter antar gambar dalam satu batch.

    Input:
        batch_metadata: list of dict, tiap dict adalah hasil get_image_metadata()
                        ditambah key "file_name" dan "mean_brightness"

    Return:
        dict { file_name: [reasons] }, hanya gambar yang tidak konsisten
    """
    if len(batch_metadata) < 2:
        return {}

    # Kumpulkan semua nilai per parameter
    exposures    = [m["exposure_compensation"] for m in batch_metadata if m["exposure_compensation"] is not None]
    isos         = [m["iso"] for m in batch_metadata if m["iso"] is not None]
    brightnesses = [m["mean_brightness"] for m in batch_metadata if m["mean_brightness"] is not None]

    # Hitung rata-rata batch sebagai acuan
    avg_exposure   = np.mean(exposures) if exposures else None
    avg_iso        = np.mean(isos) if isos else None
    avg_brightness = np.mean(brightnesses) if brightnesses else None

    inconsistent = {}

    for meta in batch_metadata:
        reasons = []
        file_name = meta["file_name"]

        if avg_exposure is not None and meta["exposure_compensation"] is not None:
            delta = abs(meta["exposure_compensation"] - avg_exposure)
            if delta > EXPOSURE_JUMP_THRESHOLD:
                reasons.append(
                    f"Exposure inconsistent with batch "
                    f"(delta: {delta:.2f} EV, threshold: {EXPOSURE_JUMP_THRESHOLD} EV)"
                )

        if avg_iso is not None and meta["iso"] is not None:
            delta = abs(meta["iso"] - avg_iso)
            if delta > ISO_JUMP_THRESHOLD:
                reasons.append(
                    f"ISO inconsistent with batch "
                    f"(delta: {delta:.0f}, threshold: {ISO_JUMP_THRESHOLD})"
                )

        if avg_brightness is not None and meta["mean_brightness"] is not None:
            delta = abs(meta["mean_brightness"] - avg_brightness)
            if delta > BRIGHTNESS_JUMP_THRESHOLD:
                reasons.append(
                    f"Brightness inconsistent with batch "
                    f"(delta: {delta:.1f}, threshold: {BRIGHTNESS_JUMP_THRESHOLD})"
                )

        if reasons:
            inconsistent[file_name] = reasons

    return inconsistent