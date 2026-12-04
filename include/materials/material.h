#ifndef MATERIAL_H
#define MATERIAL_H

#include "objects/hittable.h"
#include "helper/color.h"
#include "helper/texture.h"
#include "core/ray.h"
#include "core/vec3.h"

class material {
    public:
        virtual ~material() = default;

        virtual color emitted(float u, float v, const point3& p) const {
            return color(0, 0, 0);
        }

        virtual bool scatter(const ray& r_in, const hit_record& rec, color& attenuation, ray& scattered) const {
            return false;
        }
};

class lambertian : public material {
    public:
        lambertian(const color& albedo) : tex(make_shared<solid_color>(albedo)) {}
        lambertian(shared_ptr<texture> tex) : tex(tex) {}

        bool scatter(const ray& r_in, const hit_record& rec, color& attenuation, ray& scattered)
        const override {
            auto scatter_direction = rec.normal + random_unit_vector();
            scattered = ray(rec.p, scatter_direction);
            attenuation = tex->value(rec.u, rec.v, rec.p);
            return true;
        }

    private:
        shared_ptr<texture> tex;
};

class metal : public material {
    public:
        metal(const color& albedo, float fuzz) : albedo(albedo), fuzz(fuzz < 1 ? fuzz : 1) {}

        bool scatter(const ray& r_in, const hit_record& rec, color& attenuation, ray& scattered) const override {
            vec3 reflected = reflect(r_in.direction(), rec.normal);
            reflected = unit_vector(reflected) +  (fuzz * random_unit_vector());
            scattered = ray(rec.p, reflected);
            attenuation = albedo;
            return (dot(scattered.direction(), rec.normal) > 0);
        }
    
    private:
        color albedo;
        float fuzz;
};

class dielectric : public material {
    public:
        dielectric(float refraction_index) : refraction_index(refraction_index) {}

        bool scatter(const ray& r_in, const hit_record& rec, color& attenuation, ray& scattered) const override {
            attenuation = color(1.0, 1.0, 1.0);
            float ri = rec.front_face ? (1.0f / refraction_index) : refraction_index;

            vec3 unit_direction = unit_vector(r_in.direction());
            float cos_theta = std::fmin(dot(-unit_direction, rec.normal), 1.0f);
            float sin_theta = std::sqrt(1.0f - cos_theta * cos_theta);

            bool cannot_refract = ri * sin_theta > 1.0f;
            vec3 direction;

            if (cannot_refract || reflectance(cos_theta, ri) > random_float()) {
                direction = reflect(unit_direction, rec.normal);
            } else {
                direction = refract(unit_direction, rec.normal, ri);
            }

            scattered = ray(rec.p, direction);
            return true;
        }

    private:
        float refraction_index;

        static float reflectance(float cosine, float refraction_index) {
            auto r0 = (1.0f - refraction_index) / (1.0f + refraction_index);
            r0 = r0 * r0;
            return r0 + (1.0f - r0) * std::pow((1.0f - cosine), 5.0f);
        }
};

class diffuse_light : public material {
    public:
        diffuse_light(shared_ptr<texture> tex) : tex(tex) {}
        diffuse_light(const color& emit) : tex(make_shared<solid_color>(emit)) {}

        color emitted(float u, float v, const point3& p) const override {
            return tex->value(u, v, p);
        }

    private:
        shared_ptr<texture> tex;
};

class isotropic : public material {
    public:
        isotropic(const color& albedo) : tex(make_shared<solid_color>(albedo)) {}
        isotropic(shared_ptr<texture> tex) : tex(tex) {}

        bool scatter(const ray& r_in, const hit_record& rec, color& attenuation, ray& scattered) const override {
            scattered = ray(rec.p, random_unit_vector(), r_in.time());
            attenuation = tex->value(rec.u, rec.v, rec.p);
            return true;
        }

    private:
        shared_ptr<texture> tex;
};

class cook_torrance : public material {
    public:
        cook_torrance(const color& albedo, float roughness, float metallic = 0.0f)
            : albedo(albedo), roughness(std::clamp(roughness, 0.02f, 1.0f)), metallic(std::clamp(metallic, 0.0f, 1.0f)) {}

        bool scatter(const ray& r_in, const hit_record& rec, color& attenuation, ray& scattered) const override {
            vec3 wo = unit_vector(-r_in.direction());
            vec3 n = rec.normal;
            float NdotV = std::fmax(dot(n, wo), 0.001f);

            float r1 = random_float();
            float r2 = random_float();
            float a = roughness * roughness;
            float a2 = a * a;

            float phi = 2.0f * pi * r1;
            float cos_theta = std::sqrt((1.0f - r2) / (1.0f + (a2 - 1.0f) * r2));
            float sin_theta = std::sqrt(std::fmax(0.0f, 1.0f - cos_theta * cos_theta));

            vec3 up = (std::fabs(n.z()) < 0.999f) ? vec3(0, 0, 1) : vec3(1, 0, 0);
            vec3 tangent = unit_vector(cross(up, n));
            vec3 bitangent = cross(n, tangent);

            vec3 h = unit_vector(
                tangent * (sin_theta * std::cos(phi)) +
                bitangent * (sin_theta * std::sin(phi)) +
                n * cos_theta
            );

            vec3 wi = reflect(-wo, h);
            float NdotL = dot(n, wi);
            if (NdotL <= 0.0f) {
                return false;
            }

            float NdotH = std::fmax(dot(n, h), 0.001f);
            float VdotH = std::fmax(dot(wo, h), 0.001f);

            color F0 = color(0.04f, 0.04f, 0.04f) * (1.0f - metallic) + albedo * metallic;
            color F = F0 + (color(1.0f, 1.0f, 1.0f) - F0) * std::pow(1.0f - VdotH, 5.0f);

            float k = (roughness + 1.0f);
            k = (k * k) / 8.0f;
            float G1_V = NdotV / (NdotV * (1.0f - k) + k);
            float G1_L = NdotL / (NdotL * (1.0f - k) + k);
            float G = G1_V * G1_L;

            color spec_weight = F * (G * VdotH / (NdotV * NdotH));
            attenuation = spec_weight + (1.0f - metallic) * albedo * 0.25f;
            scattered = ray(rec.p, wi, r_in.time());
            return true;
        }

    private:
        color albedo;
        float roughness;
        float metallic;
};

#endif