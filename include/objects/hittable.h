#ifndef HITTABLE_H
#define HITTABLE_H

#include "core/rtweekend.h"
#include "core/ray.h"
#include "core/vec3.h"
#include "helper/interval.h"
#include "helper/aabb.h"

class material;

class hit_record {
    public:
        point3 p;
        vec3 normal;
        shared_ptr<material> mat;
        float t;
        float u = 0;
        float v = 0;
        bool front_face;

    void set_face_normal(const ray& r, const vec3& outward_normal) {
        front_face = dot(r.direction(), outward_normal) < 0;
        normal = front_face ? outward_normal : -outward_normal;
    }
};

class hittable {
    public:
        virtual ~hittable() = default;

        virtual bool hit(const ray& r, interval ray_t, hit_record& rec) const = 0;

        virtual aabb bounding_box() const = 0;
};

#endif
