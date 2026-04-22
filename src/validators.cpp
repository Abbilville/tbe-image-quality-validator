#include "iqv/validators.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>

#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

namespace iqv {
namespace {

CheckResult fail(const std::string& reason) {
    return CheckResult{false, {reason}};
}

std::string format_fixed(double value, int precision) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(precision) << value;
    return oss.str();
}

std::string format_percent(double ratio) {
    return format_fixed(ratio * 100.0, 1) + "%";
}

}  // namespace

CheckResult validate_exposure(std::optional<double> exposure_compensation, const AppConfig& config) {
    if (!exposure_compensation.has_value()) {
        return fail("Exposure compensation data not found in EXIF");
    }

    if (exposure_compensation.value() < config.exposure.min) {
        return fail(
            "Image underexposed (EV: " + format_fixed(exposure_compensation.value(), 1) +
            ", min: " + format_fixed(config.exposure.min, 1) + ")");
    }

    if (exposure_compensation.value() > config.exposure.max) {
        return fail(
            "Image overexposed (EV: " + format_fixed(exposure_compensation.value(), 1) +
            ", max: " + format_fixed(config.exposure.max, 1) + ")");
    }

    return CheckResult{};
}

CheckResult validate_iso(std::optional<int> iso, const AppConfig& config) {
    if (!iso.has_value()) {
        return fail("ISO data not found in EXIF");
    }

    if (iso.value() <= 0) {
        return fail("Invalid ISO value (" + std::to_string(iso.value()) + ")");
    }

    if (iso.value() > config.iso.absolute_max) {
        return fail(
            "ISO too high (" + std::to_string(iso.value()) +
            ", max allowed: " + std::to_string(config.iso.absolute_max) + ")");
    }

    if (iso.value() > config.iso.ideal_max) {
        return fail(
            "ISO above ideal range (" + std::to_string(iso.value()) +
            ", ideal max: " + std::to_string(config.iso.ideal_max) +
            ", absolute max: " + std::to_string(config.iso.absolute_max) + ")");
    }

    return CheckResult{};
}

CheckResult validate_shutter_speed(std::optional<double> shutter_speed, const AppConfig& config) {
    if (!shutter_speed.has_value()) {
        return fail("Shutter speed data not found in EXIF");
    }

    if (shutter_speed.value() <= 0.0) {
        return fail("Invalid shutter speed value");
    }

    const double min_speed = 1.0 / static_cast<double>(config.shutter_speed.min_fraction);

    if (shutter_speed.value() > min_speed) {
        const int actual_fraction = static_cast<int>(std::round(1.0 / shutter_speed.value()));
        return fail(
            "Shutter speed too slow (1/" + std::to_string(actual_fraction) +
            "s, minimum: 1/" + std::to_string(config.shutter_speed.min_fraction) + "s)");
    }

    return CheckResult{};
}

CheckResult validate_white_balance(
    std::optional<int> white_balance_mode,
    std::optional<int> color_temperature,
    const AppConfig& config) {
    std::vector<std::string> reasons;

    if (!white_balance_mode.has_value()) {
        reasons.push_back("White balance data not found in EXIF");
    } else if (white_balance_mode.value() == 0) {
        reasons.push_back("White balance is set to Auto (must be Manual for consistency)");
    }

    if (color_temperature.has_value()) {
        if (color_temperature.value() < config.white_balance.min_kelvin) {
            reasons.push_back(
                "Color temperature too cool (" + std::to_string(color_temperature.value()) +
                "K, min: " + std::to_string(config.white_balance.min_kelvin) + "K)");
        } else if (color_temperature.value() > config.white_balance.max_kelvin) {
            reasons.push_back(
                "Color temperature too warm (" + std::to_string(color_temperature.value()) +
                "K, max: " + std::to_string(config.white_balance.max_kelvin) + "K)");
        }
    }

    return CheckResult{reasons.empty(), reasons};
}

CheckResult validate_brightness(const std::filesystem::path& image_path, const AppConfig& config) {
    const cv::Mat image = cv::imread(image_path.string(), cv::IMREAD_COLOR);
    if (image.empty()) {
        return CheckResult{false, {"Failed to read image file"}};
    }

    cv::Mat gray;
    cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);

    const double mean_brightness = cv::mean(gray)[0];

    cv::Mat histogram;
    const int hist_size = 256;
    const float range[] = {0.0F, 256.0F};
    const float* hist_range = {range};
    cv::calcHist(&gray, 1, nullptr, cv::Mat(), histogram, 1, &hist_size, &hist_range, true, false);

    const double total_pixels = static_cast<double>(gray.total());
    if (total_pixels <= 0.0) {
        return CheckResult{false, {"Image has no pixel data"}};
    }

    const int dark_threshold = std::clamp(config.brightness.histogram_dark_threshold, 0, 255);
    const int bright_threshold = std::clamp(config.brightness.histogram_bright_threshold, 0, 255);

    const double dark_pixels = cv::sum(histogram.rowRange(0, dark_threshold + 1))[0];
    const double bright_pixels = cv::sum(histogram.rowRange(bright_threshold, 256))[0];

    const double dark_ratio = dark_pixels / total_pixels;
    const double bright_ratio = bright_pixels / total_pixels;

    std::vector<std::string> reasons;

    if (mean_brightness < config.brightness.min_mean) {
        reasons.push_back(
            "Image too dark (brightness: " + format_fixed(mean_brightness, 1) +
            ", min: " + format_fixed(config.brightness.min_mean, 1) + ")");
    }

    if (mean_brightness > config.brightness.max_mean) {
        reasons.push_back(
            "Image too bright (brightness: " + format_fixed(mean_brightness, 1) +
            ", max: " + format_fixed(config.brightness.max_mean, 1) + ")");
    }

    if (dark_ratio > config.brightness.max_dark_ratio) {
        reasons.push_back(
            "Histogram skewed too far left (dark pixel ratio: " + format_percent(dark_ratio) +
            ", max: " + format_percent(config.brightness.max_dark_ratio) + ")");
    }

    if (bright_ratio > config.brightness.max_bright_ratio) {
        reasons.push_back(
            "Histogram skewed too far right (bright pixel ratio: " + format_percent(bright_ratio) +
            ", max: " + format_percent(config.brightness.max_bright_ratio) + ")");
    }

    return CheckResult{reasons.empty(), reasons};
}

CheckResult validate_sharpness(const std::filesystem::path& image_path, const AppConfig& config) {
    const cv::Mat image = cv::imread(image_path.string(), cv::IMREAD_COLOR);
    if (image.empty()) {
        return fail("Failed to read image file");
    }

    cv::Mat gray;
    cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);

    cv::Mat laplacian;
    cv::Laplacian(gray, laplacian, CV_64F);

    cv::Scalar mean;
    cv::Scalar stddev;
    cv::meanStdDev(laplacian, mean, stddev);
    const double laplacian_variance = stddev[0] * stddev[0];

    if (laplacian_variance < config.sharpness.min_laplacian) {
        return fail(
            "Motion blur detected (sharpness score: " + format_fixed(laplacian_variance, 1) +
            ", min: " + format_fixed(config.sharpness.min_laplacian, 1) + ")");
    }

    return CheckResult{};
}

CheckResult validate_noise_level(const std::filesystem::path& image_path, const AppConfig& config) {
    const cv::Mat image = cv::imread(image_path.string(), cv::IMREAD_COLOR);
    if (image.empty()) {
        return fail("Failed to read image file");
    }

    std::vector<cv::Mat> channels;
    cv::split(image, channels);

    if (channels.empty()) {
        return fail("Image channels not found");
    }

    double std_sum = 0.0;
    for (const auto& channel : channels) {
        cv::Scalar mean;
        cv::Scalar stddev;
        cv::meanStdDev(channel, mean, stddev);
        std_sum += stddev[0];
    }

    const double avg_std = std_sum / static_cast<double>(channels.size());

    if (avg_std > config.noise.max_std) {
        return fail(
            "Noise level too high (noise score: " + format_fixed(avg_std, 1) +
            ", max: " + format_fixed(config.noise.max_std, 1) + ")");
    }

    return CheckResult{};
}

}  // namespace iqv
