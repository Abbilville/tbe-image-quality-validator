#include "iqv/validator.h"

#include <filesystem>
#include <unordered_map>

#include "iqv/file_handler.h"
#include "iqv/metadata.h"
#include "iqv/scorer.h"
#include "iqv/validators.h"

namespace iqv {
namespace fs = std::filesystem;
namespace {

void append_reasons(std::vector<std::string>& reasons, const CheckResult& result) {
    for (const auto& reason : result.reasons) {
        if (!reason.empty()) {
            reasons.push_back(reason);
        }
    }
}

std::string to_posix_relative(const fs::path& path, const fs::path& root_dir) {
    try {
        return fs::relative(path, root_dir).generic_string();
    } catch (...) {
        return path.generic_string();
    }
}

}  // namespace

ValidationResult validate_image(
    const fs::path& image_path,
    const AppConfig& config,
    const fs::path& project_root) {
    const fs::path absolute_path = fs::absolute(image_path);

    std::string file_name = absolute_path.filename().string();
    if (file_name.empty()) {
        file_name = image_path.string();
    }

    if (!fs::exists(absolute_path) || !fs::is_regular_file(absolute_path)) {
        return ValidationResult{
            file_name,
            std::nullopt,
            "INVALID",
            0,
            {"File not found: " + image_path.string()},
        };
    }

    const ImageMetadata metadata = get_image_metadata(absolute_path);

    std::vector<std::string> reasons;
    std::unordered_map<std::string, bool> check_results;

    const CheckResult exposure_result = validate_exposure(metadata.exposure_compensation, config);
    check_results["exposure"] = exposure_result.valid;
    append_reasons(reasons, exposure_result);

    const CheckResult iso_result = validate_iso(metadata.iso, config);
    check_results["iso"] = iso_result.valid;
    append_reasons(reasons, iso_result);

    const CheckResult shutter_result = validate_shutter_speed(metadata.shutter_speed, config);
    check_results["shutter_speed"] = shutter_result.valid;
    append_reasons(reasons, shutter_result);

    const CheckResult wb_result =
        validate_white_balance(metadata.white_balance_mode, metadata.color_temperature, config);
    check_results["white_balance"] = wb_result.valid;
    append_reasons(reasons, wb_result);

    const CheckResult brightness_result = validate_brightness(absolute_path, config);
    check_results["brightness"] = brightness_result.valid;
    append_reasons(reasons, brightness_result);

    const CheckResult sharpness_result = validate_sharpness(absolute_path, config);
    check_results["sharpness"] = sharpness_result.valid;
    append_reasons(reasons, sharpness_result);

    const CheckResult noise_result = validate_noise_level(absolute_path, config);
    check_results["noise"] = noise_result.valid;
    append_reasons(reasons, noise_result);

    const int score = calculate_score(check_results, config);
    std::string status = reasons.empty() ? "VALID" : "INVALID";

    const std::string target_folder_name = (status == "VALID") ? "valid_images" : "invalid_images";
    const fs::path target_folder = project_root / target_folder_name;

    std::optional<std::string> output_path;
    try {
        const fs::path copied_path = copy_image_safely(absolute_path, target_folder);
        output_path = to_posix_relative(copied_path, project_root);
    } catch (const std::exception& ex) {
        reasons.push_back("Failed to copy image to " + target_folder_name + ": " + ex.what());
    }

    if (!reasons.empty()) {
        status = "INVALID";
    }

    return ValidationResult{file_name, output_path, status, score, reasons};
}

}  // namespace iqv
