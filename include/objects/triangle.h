#ifndef TRIANGLE_H
#define TRIANGLE_H

#include "objects/hittable.h"

class triangle : public hittable {
public:
    triangle(const point3& v0, const point3& v1, const point3& v2, shared_ptr<material> mat)
        : v0(v0), v1(v1), v2(v2), mat(mat) {
        auto min_pt = point3(
            std::fmin(v0.x(), std::fmin(v1.x(), v2.x())),
            std::fmin(v0.y(), std::fmin(v1.y(), v2.y())),
            std::fmin(v0.z(), std::fmin(v1.z(), v2.z()))
        );
        auto max_pt = point3(
            std::fmax(v0.x(), std::fmax(v1.x(), v2.x())),
            std::fmax(v0.y(), std::fmax(v1.y(), v2.y())),
            std::fmax(v0.z(), std::fmax(v1.z(), v2.z()))
        );
        bbox = aabb(min_pt, max_pt);
    }

    
    bool hit(const ray& r, interval ray_t, hit_record& rec) const override {

        float t;

        
        if (!intersect_plane(r, t))
            return false;

        
        if (!ray_t.surrounds(t))
            return false;

        
        point3 p = r.at(t);

        
        if (!inside_triangle(p))
            return false;

        
        rec.t = t;
        rec.p = p;
        rec.set_face_normal(r, get_normal());
        rec.mat = mat;

        return true;
    }

    aabb bounding_box() const override { return bbox; }

private:
    point3 v0;
    point3 v1;
    point3 v2;
    shared_ptr<material> mat;
    aabb bbox;

    
    vec3 get_normal() const {
        vec3 edge0 = v1 - v0;
        vec3 edge1 = v2 - v0;

        return unit_vector(cross(edge0, edge1));
    }

    
    bool intersect_plane(const ray& r, float& t) const {
        vec3 normal = get_normal();

        float denom = dot(r.direction(), normal);

        
        if (fabs(denom) < 1e-8)
            return false;

        t = dot(v0 - r.origin(), normal) / denom;

        return true;
    }

    
    bool inside_triangle(const point3& p) const {

        
        vec3 cp0 = cross(v1 - v0, p - v0);
        vec3 cp0_ref = cross(v1 - v0, v2 - v0);

        if (dot(cp0, cp0_ref) < 0)
            return false;

        
        vec3 cp1 = cross(v2 - v1, p - v1);
        vec3 cp1_ref = cross(v2 - v1, v0 - v1);

        if (dot(cp1, cp1_ref) < 0)
            return false;

        
        vec3 cp2 = cross(v0 - v2, p - v2);
        vec3 cp2_ref = cross(v0 - v2, v1 - v2);

        if (dot(cp2, cp2_ref) < 0)
            return false;

        return true;
    }
};

#endif