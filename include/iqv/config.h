#pragma once

#include <filesystem>
#include <string>
#include <unordered_map>

namespace iqv {

struct ExposureConfig {
    double min = -0.7;
    double max = 0.2;
};

struct IsoConfig {
    int ideal_max = 200;
    int absolute_max = 400;
};

struct ShutterSpeedConfig {
    int min_fraction = 500;
    int ideal_fraction = 800;
};

struct WhiteBalanceConfig {
    int min_kelvin = 5200;
    int max_kelvin = 6500;
};

struct BrightnessConfig {
    double min_mean = 40.0;
    double max_mean = 220.0;
    int histogram_dark_threshold = 40;
    int histogram_bright_threshold = 215;
    double max_dark_ratio = 0.55;
    double max_bright_ratio = 0.55;
};

struct SharpnessConfig {
    double min_laplacian = 100.0;
};

struct NoiseConfig {
    double max_std = 25.0;
};

struct ScoringConfig {
    std::unordered_map<std::string, int> weights;
};

struct AppConfig {
    ExposureConfig exposure;
    IsoConfig iso;
    ShutterSpeedConfig shutter_speed;
    WhiteBalanceConfig white_balance;
    BrightnessConfig brightness;
    SharpnessConfig sharpness;
    NoiseConfig noise;
    ScoringConfig scoring;
};

AppConfig load_config(const std::filesystem::path& config_path);

}  // namespace iqv
