import os
from models import ValidationResult
from utils.file_handler import copy_image_safely
from utils.metadata import get_image_metadata
from utils.scorer import calculate_score
from validators.brightness import validate_brightness
from validators.exposure import validate_exposure
from validators.iso import validate_iso
from validators.noise_level import validate_noise_level
from validators.sharpness import validate_sharpness
from validators.shutter_speed import validate_shutter_speed
from validators.white_balance import validate_white_balance

def _append_reason(reasons: list[str], reason: str | list[str] | None) -> None:
    if reason is None:
        return

    if isinstance(reason, list):
        for item in reason:
            if item:
                reasons.append(item)
        return

    reasons.append(reason)

def _to_posix_relative(path: str, root_dir: str) -> str:
    rel_path = os.path.relpath(path, root_dir)
    return rel_path.replace("\\", "/")

def validate_image(image_path: str) -> ValidationResult:
    """
    Jalankan seluruh validator untuk satu gambar dan hasilkan
    output VALID/INVALID + alasan + skor + output_path.
    """
    project_root = os.path.dirname(os.path.abspath(__file__))
    absolute_path = os.path.abspath(image_path)
    file_name = os.path.basename(absolute_path) or image_path

    if not os.path.isfile(absolute_path):
        return ValidationResult(
            status="INVALID",
            file_name=file_name,
            output_path=None,
            score=0,
            reasons=[f"File not found: {image_path}"],
        )

    metadata = get_image_metadata(absolute_path)
    reasons: list[str] = []
    check_results: dict[str, bool] = {}

    exposure_valid, exposure_reason = validate_exposure(metadata.get("exposure_compensation"))
    check_results["exposure"] = exposure_valid
    _append_reason(reasons, exposure_reason)

    iso_valid, iso_reason = validate_iso(metadata.get("iso"))
    check_results["iso"] = iso_valid
    _append_reason(reasons, iso_reason)

    shutter_valid, shutter_reason = validate_shutter_speed(metadata.get("shutter_speed"))
    check_results["shutter_speed"] = shutter_valid
    _append_reason(reasons, shutter_reason)

    wb_valid, wb_reasons = validate_white_balance(
        metadata.get("white_balance_mode"),
        metadata.get("color_temperature"),
    )
    check_results["white_balance"] = wb_valid
    _append_reason(reasons, wb_reasons)

    brightness_valid, brightness_reasons = validate_brightness(absolute_path)
    check_results["brightness"] = brightness_valid
    _append_reason(reasons, brightness_reasons)

    sharpness_valid, sharpness_reason = validate_sharpness(absolute_path)
    check_results["sharpness"] = sharpness_valid
    _append_reason(reasons, sharpness_reason)

    noise_valid, noise_reason = validate_noise_level(absolute_path)
    check_results["noise"] = noise_valid
    _append_reason(reasons, noise_reason)

    score = calculate_score(check_results)
    status = "VALID" if len(reasons) == 0 else "INVALID"

    target_folder_name = "valid_images" if status == "VALID" else "invalid_images"
    target_folder = os.path.join(project_root, target_folder_name)

    output_path = None
    try:
        copied_path = copy_image_safely(absolute_path, target_folder)
        output_path = _to_posix_relative(copied_path, project_root)
    except OSError as exc:
        reasons.append(f"Failed to copy image to {target_folder_name}: {exc}")

    if reasons:
        status = "INVALID"

    return ValidationResult(
        status=status,
        file_name=file_name,
        output_path=output_path,
        score=score,
        reasons=reasons,
    )
