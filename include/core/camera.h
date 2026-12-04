#ifndef CAMERA_H
#define CAMERA_H

#include "core/rtweekend.h"
#include <iostream>

#include "objects/hittable.h"
#include "outputting/pixel_buffer.h"
#include "materials/material.h"

class camera {
    public:
        float aspect_ratio = 1.0;
        int image_width = 100;
        int samples_per_pixel = 10;
        int max_depth = 10;

        float vfov = 90;
        point3 lookfrom = point3(0, 0, 0);
        point3 lookat = point3(0, 0, -1);
        vec3 vup = vec3(0, 1, 0);   

        const pixel_buffer& render(const hittable& world) {
            initialize();

            

            for(int j=0; j<image_height; j++) {
                

                for(int i = 0; i < image_width; i++) {
                    color pixel_color(0, 0, 0);
                    for(int sample = 0; sample < samples_per_pixel; sample++) {
                        ray r = get_ray(i, j);
                        pixel_color += ray_color(r, max_depth, world);
                    }

                    
                    buffer.set_pixel(i, j, pixel_samples_scale * pixel_color);
                }
            }

            
            return buffer;
        }
    
    private:
        int image_height;
        float pixel_samples_scale;
        point3 center;
        point3 pixel00_loc;
        vec3 pixel_delta_u;
        vec3 pixel_delta_v;
        vec3 u, v, w;

        pixel_buffer buffer;

        void initialize() {
            image_height = int(image_width / aspect_ratio);
            image_height = (image_height < 1) ? 1 : image_height;

            buffer = pixel_buffer(image_width, image_height);

            pixel_samples_scale = 1.f / samples_per_pixel;

            center = lookfrom;

            auto focal_length = (lookfrom - lookat).length();
            auto theta = degrees_to_radians(vfov);
            auto h = std::tan(theta/2);
            auto viewport_height = 2* h * focal_length;
            auto viewport_width = viewport_height * (float(image_width)/image_height);

            
            w = unit_vector(lookfrom - lookat);
            u = unit_vector(cross(vup, w));
            v = cross(w, u);

            vec3 viewport_u = viewport_width * u; 
            vec3 viewport_v = viewport_height * -v; 

            pixel_delta_u = viewport_u / image_width;
            pixel_delta_v = viewport_v / image_height;

            auto viewport_upper_left = center - (focal_length * w) - viewport_u/2 - viewport_v/2;
            pixel00_loc = viewport_upper_left + 0.5f * (pixel_delta_u + pixel_delta_v);
        }

        ray get_ray(int i, int j) {

            auto offset = sample_square();
            auto pixel_sample = pixel00_loc + ((i + offset.x()) * pixel_delta_u) + ((j + offset.y()) * pixel_delta_v);

            auto ray_origin = center;
            auto ray_direction = pixel_sample - ray_origin;

            return ray(ray_origin, ray_direction);
        }

        vec3 sample_square() const {
            return vec3(random_float() - 0.5, random_float() - 0.5, 0);
        }

        color ray_color(const ray& r, int depth, const hittable& world) const {

            if(depth <= 0) {
                return color(0, 0, 0);
            }

            hit_record rec;

            if (world.hit(r, interval(0.001, infinity), rec)) {
                ray scattered;
                color attenuation;
                color color_from_emission = rec.mat->emitted(rec.p);

                if(!rec.mat->scatter(r, rec, attenuation, scattered)) {
                    return color_from_emission;
                }

                color color_from_scatter = attenuation * ray_color(scattered, depth-1, world);
                return color_from_emission + color_from_scatter;
            }

            vec3 unit_direction = unit_vector(r.direction());
            auto a = 0.5f*(unit_direction.y() + 1.f);
            return (1.f-a)*color(1.0, 1.0, 1.0) + a*color(0.5f, 0.7f, 1.f);
        }
};

#endif