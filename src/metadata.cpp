#include "iqv/metadata.h"

#include <exception>
#include <string>

#include <exiv2/exiv2.hpp>

namespace iqv {
namespace {

std::optional<int> exif_int(const Exiv2::ExifData& exif_data, const char* key_name) {
    const auto it = exif_data.findKey(Exiv2::ExifKey(key_name));
    if (it == exif_data.end() || it->count() == 0) {
        return std::nullopt;
    }

    try {
        return static_cast<int>(it->toInt64(0));
    } catch (const std::exception&) {
        return std::nullopt;
    }
}

std::optional<double> exif_rational(const Exiv2::ExifData& exif_data, const char* key_name) {
    const auto it = exif_data.findKey(Exiv2::ExifKey(key_name));
    if (it == exif_data.end() || it->count() == 0) {
        return std::nullopt;
    }

    try {
        const Exiv2::Rational rational_value = it->toRational(0);
        if (rational_value.second == 0) {
            return std::nullopt;
        }

        return static_cast<double>(rational_value.first) / static_cast<double>(rational_value.second);
    } catch (const std::exception&) {
        return std::nullopt;
    }
}

}  // namespace

ImageMetadata get_image_metadata(const std::filesystem::path& image_path) {
    ImageMetadata metadata;

    try {
        auto image = Exiv2::ImageFactory::open(image_path.string());
        if (!image.get()) {
            return metadata;
        }

        image->readMetadata();
        const Exiv2::ExifData& exif_data = image->exifData();
        if (exif_data.empty()) {
            return metadata;
        }

        metadata.iso = exif_int(exif_data, "Exif.Photo.ISOSpeedRatings");
        metadata.shutter_speed = exif_rational(exif_data, "Exif.Photo.ExposureTime");
        metadata.exposure_compensation = exif_rational(exif_data, "Exif.Photo.ExposureBiasValue");
        metadata.white_balance_mode = exif_int(exif_data, "Exif.Photo.WhiteBalance");
        metadata.color_temperature = exif_int(exif_data, "Exif.Photo.LightSource");
    } catch (const std::exception&) {
        return metadata;
    }

    return metadata;
}

}  // namespace iqv
