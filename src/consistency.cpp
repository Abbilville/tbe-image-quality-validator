#include "iqv/consistency.h"

#include <cmath>
#include <unordered_map>

namespace iqv {
namespace {

constexpr double kExposureJumpThreshold = 0.5;
constexpr double kIsoJumpThreshold = 100.0;
constexpr double kBrightnessJumpThreshold = 30.0;

std::optional<double> average(const std::vector<double>& values) {
    if (values.empty()) {
        return std::nullopt;
    }

    double sum = 0.0;
    for (const double value : values) {
        sum += value;
    }
    return sum / static_cast<double>(values.size());
}

}  // namespace

std::unordered_map<std::string, std::vector<std::string>> check_consistency(
    const std::vector<BatchMetadata>& batch_metadata) {
    if (batch_metadata.size() < 2) {
        return {};
    }

    std::vector<double> exposures;
    std::vector<double> isos;
    std::vector<double> brightnesses;

    for (const auto& meta : batch_metadata) {
        if (meta.exposure_compensation.has_value()) {
            exposures.push_back(meta.exposure_compensation.value());
        }
        if (meta.iso.has_value()) {
            isos.push_back(static_cast<double>(meta.iso.value()));
        }
        if (meta.mean_brightness.has_value()) {
            brightnesses.push_back(meta.mean_brightness.value());
        }
    }

    const std::optional<double> avg_exposure = average(exposures);
    const std::optional<double> avg_iso = average(isos);
    const std::optional<double> avg_brightness = average(brightnesses);

    std::unordered_map<std::string, std::vector<std::string>> inconsistent;

    for (const auto& meta : batch_metadata) {
        std::vector<std::string> reasons;

        if (avg_exposure.has_value() && meta.exposure_compensation.has_value()) {
            const double delta = std::abs(meta.exposure_compensation.value() - avg_exposure.value());
            if (delta > kExposureJumpThreshold) {
                reasons.push_back(
                    "Exposure inconsistent with batch (delta: " + std::to_string(delta) +
                    " EV, threshold: " + std::to_string(kExposureJumpThreshold) + " EV)");
            }
        }

        if (avg_iso.has_value() && meta.iso.has_value()) {
            const double delta = std::abs(static_cast<double>(meta.iso.value()) - avg_iso.value());
            if (delta > kIsoJumpThreshold) {
                reasons.push_back(
                    "ISO inconsistent with batch (delta: " + std::to_string(delta) +
                    ", threshold: " + std::to_string(kIsoJumpThreshold) + ")");
            }
        }

        if (avg_brightness.has_value() && meta.mean_brightness.has_value()) {
            const double delta = std::abs(meta.mean_brightness.value() - avg_brightness.value());
            if (delta > kBrightnessJumpThreshold) {
                reasons.push_back(
                    "Brightness inconsistent with batch (delta: " + std::to_string(delta) +
                    ", threshold: " + std::to_string(kBrightnessJumpThreshold) + ")");
            }
        }

        if (!reasons.empty()) {
            inconsistent[meta.file_name] = reasons;
        }
    }

    return inconsistent;
}

}  // namespace iqv
