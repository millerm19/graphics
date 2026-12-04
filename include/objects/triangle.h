#ifndef TRIANGLE_H
#define TRIANGLE_H

#include "objects/hittable.h"

class triangle : public hittable {
public:
    triangle(const point3& v0, const point3& v1, const point3& v2, shared_ptr<material> mat)
        : v0(v0), v1(v1), v2(v2), mat(mat), has_normals(false), has_uvs(false) {
        init_geometry();
    }

    triangle(
        const point3& v0, const point3& v1, const point3& v2,
        const vec3& uv0, const vec3& uv1, const vec3& uv2,
        shared_ptr<material> mat
    ) : v0(v0), v1(v1), v2(v2), uv0(uv0), uv1(uv1), uv2(uv2), mat(mat), has_normals(false), has_uvs(true) {
        init_geometry();
    }

    triangle(
        const point3& v0, const point3& v1, const point3& v2,
        const vec3& n0, const vec3& n1, const vec3& n2,
        const vec3& uv0, const vec3& uv1, const vec3& uv2,
        shared_ptr<material> mat,
        bool has_normals = true,
        bool has_uvs = true
    ) : v0(v0), v1(v1), v2(v2), n0(n0), n1(n1), n2(n2), uv0(uv0), uv1(uv1), uv2(uv2),
        mat(mat), has_normals(has_normals), has_uvs(has_uvs) {
        init_geometry();
    }

    bool hit(const ray& r, interval ray_t, hit_record& rec) const override {
        float denom = dot(r.direction(), unit_n);
        if (std::fabs(denom) < 1e-8f)
            return false;

        float t = dot(v0 - r.origin(), unit_n) / denom;
        if (!ray_t.surrounds(t))
            return false;

        point3 p = r.at(t);

        float nn = dot(raw_n, raw_n);
        if (nn < 1e-12f)
            return false;

        float alpha = dot(raw_n, cross(v2 - v1, p - v1)) / nn;
        float beta  = dot(raw_n, cross(v0 - v2, p - v2)) / nn;
        float gamma = dot(raw_n, cross(v1 - v0, p - v0)) / nn;

        if (alpha < 0.0f || beta < 0.0f || gamma < 0.0f)
            return false;

        rec.t = t;
        rec.p = p;

        vec3 outward_normal = has_normals
            ? unit_vector(alpha * n0 + beta * n1 + gamma * n2)
            : unit_n;
        rec.set_face_normal(r, outward_normal);

        if (has_uvs) {
            rec.u = alpha * uv0.x() + beta * uv1.x() + gamma * uv2.x();
            rec.v = alpha * uv0.y() + beta * uv1.y() + gamma * uv2.y();
        } else {
            rec.u = beta;
            rec.v = gamma;
        }

        rec.mat = mat;
        return true;
    }

    aabb bounding_box() const override { return bbox; }

private:
    point3 v0, v1, v2;
    vec3 n0, n1, n2;
    vec3 uv0, uv1, uv2;
    vec3 raw_n;
    vec3 unit_n;
    shared_ptr<material> mat;
    bool has_normals;
    bool has_uvs;
    aabb bbox;

    void init_geometry() {
        raw_n = cross(v1 - v0, v2 - v0);
        unit_n = unit_vector(raw_n);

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
};

#endif
