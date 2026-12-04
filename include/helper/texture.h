#ifndef TEXTURE_H
#define TEXTURE_H

#include "core/rtweekend.h"
#include "helper/color.h"
#include "helper/perlin.h"
#include "third_party/stb_image.h"
#include <iostream>

class texture {
    public:
        virtual ~texture() = default;

        virtual color value(float u, float v, const point3& p) const = 0;
};

class solid_color : public texture {
    public:
        solid_color(const color& albedo) : albedo(albedo) {}

        solid_color(float red, float green, float blue) : solid_color(color(red, green, blue)) {}

        color value(float u, float v, const point3& p) const override {
            return albedo;
        }

    private:
        color albedo;
};

class image_texture : public texture {
    public:
        image_texture(const char* filename) {
            int n = 3;
            data = stbi_load(filename, &width, &height, &bytes_per_pixel, n);
            if (!data) {
                std::cerr << "ERROR: Could not load texture image file '" << filename << "'.\n";
                width = height = 0;
            }
        }

        ~image_texture() {
            stbi_image_free(data);
        }

        color value(float u, float v, const point3& p) const override {
            if (height <= 0 || !data) return color(0, 1, 1);

            u = u - std::floor(u);
            v = v - std::floor(v);

            auto i = int(u * width);
            auto j = int((1.0f - v) * height);

            if (i >= width) i = width - 1;
            if (j >= height) j = height - 1;
            if (i < 0) i = 0;
            if (j < 0) j = 0;

            auto color_scale = 1.0f / 255.0f;
            auto pixel = data + j * width * 3 + i * 3;

            return color(color_scale * pixel[0], color_scale * pixel[1], color_scale * pixel[2]);
        }

    private:
        unsigned char* data = nullptr;
        int width = 0, height = 0;
        int bytes_per_pixel = 0;
};

class noise_texture : public texture {
    public:
        noise_texture(float scale) : scale(scale) {}

        color value(float u, float v, const point3& p) const override {
            return color(0.5f, 0.5f, 0.5f) * (1.0f + std::sin(scale * p.z() + 10.0f * noise.turb(p, 7)));
        }

    private:
        perlin noise;
        float scale;
};

#endif
