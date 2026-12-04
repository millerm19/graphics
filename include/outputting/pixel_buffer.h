#ifndef PIXEL_BUFFER_H
#define PIXEL_BUFFER_H

#include <algorithm>
#include <vector>
#include "helper/color.h"

#include "third_party/stb_image_write.h"

class pixel_buffer {
public:
    pixel_buffer() : image_width(0), image_height(0) {}

    pixel_buffer(int width, int height)
        : image_width(width), image_height(height),
          pixels(width * height * 3, 0) {}

    void set_pixel(int x, int y, const color& pixel_color) {
        int index = (y * image_width + x) * 3;

        double r = std::clamp<double>(linear_to_gamma(pixel_color.x()), 0.0, 0.999);
        double g = std::clamp<double>(linear_to_gamma(pixel_color.y()), 0.0, 0.999);
        double b = std::clamp<double>(linear_to_gamma(pixel_color.z()), 0.0, 0.999);

        pixels[index + 0] = static_cast<unsigned char>(256.0 * r);
        pixels[index + 1] = static_cast<unsigned char>(256.0 * g);
        pixels[index + 2] = static_cast<unsigned char>(256.0 * b);
    }

    int width() const { return image_width; }
    int height() const { return image_height; }

    const unsigned char* data() const {
        return pixels.data();
    }

    int bytes_per_row() const {
        return image_width * 3;
    }

    void save_to_image(const char* file) const {
        stbi_write_png(
            file,
            width(),
            height(),
            3,
            data(),
            bytes_per_row()
        );
    }

private:
    int image_width;
    int image_height;
    std::vector<unsigned char> pixels;
};

#endif
