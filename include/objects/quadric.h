#ifndef QUADRIC_H
#define QUADRIC_H

#include "objects/hittable.h"

class quadric : public hittable {
    public:
        quadric(
            float A, float B, float C,
            float D, float E, float F,
            float G, float H, float I,
            float J,
            const aabb& bounds,
            shared_ptr<material> mat
        ) : A(A), B(B), C(C), D(D), E(E), F(F), G(G), H(H), I(I), J(J),
            bbox(bounds), mat(mat) {}

        static shared_ptr<quadric> ellipsoid(const point3& center, const vec3& radii, shared_ptr<material> mat) {
            float rx2 = radii.x() * radii.x();
            float ry2 = radii.y() * radii.y();
            float rz2 = radii.z() * radii.z();
            float A = 1.0f / rx2;
            float B = 1.0f / ry2;
            float C = 1.0f / rz2;
            float G = -2.0f * center.x() / rx2;
            float H = -2.0f * center.y() / ry2;
            float I = -2.0f * center.z() / rz2;
            float J = (center.x() * center.x()) / rx2
                    + (center.y() * center.y()) / ry2
                    + (center.z() * center.z()) / rz2 - 1.0f;
            aabb bounds(center - radii, center + radii);
            return make_shared<quadric>(A, B, C, 0, 0, 0, G, H, I, J, bounds, mat);
        }

        static shared_ptr<quadric> cylinder_y(const point3& center, float radius, float height, shared_ptr<material> mat) {
            float r2 = radius * radius;
            float A = 1.0f / r2;
            float C = 1.0f / r2;
            float G = -2.0f * center.x() / r2;
            float I = -2.0f * center.z() / r2;
            float J = (center.x() * center.x() + center.z() * center.z()) / r2 - 1.0f;
            vec3 half(radius, height * 0.5f, radius);
            aabb bounds(center - half, center + half);
            return make_shared<quadric>(A, 0, C, 0, 0, 0, G, 0, I, J, bounds, mat);
        }

        static shared_ptr<quadric> cone_y(const point3& apex, float slope, float height, shared_ptr<material> mat) {
            float k2 = slope * slope;
            float A = 1.0f;
            float B = -k2;
            float C = 1.0f;
            float G = -2.0f * apex.x();
            float H = 2.0f * k2 * apex.y();
            float I = -2.0f * apex.z();
            float J = apex.x() * apex.x() - k2 * apex.y() * apex.y() + apex.z() * apex.z();
            float r = slope * height;
            aabb bounds(
                point3(apex.x() - r, apex.y() - height, apex.z() - r),
                point3(apex.x() + r, apex.y(),          apex.z() + r)
            );
            return make_shared<quadric>(A, B, C, 0, 0, 0, G, H, I, J, bounds, mat);
        }

        bool hit(const ray& r, interval ray_t, hit_record& rec) const override {
            const point3& o = r.origin();
            const vec3& d = r.direction();

            float a = A*d.x()*d.x() + B*d.y()*d.y() + C*d.z()*d.z()
                    + D*d.x()*d.y() + E*d.x()*d.z() + F*d.y()*d.z();

            float b = 2.0f*(A*o.x()*d.x() + B*o.y()*d.y() + C*o.z()*d.z())
                    + D*(o.x()*d.y() + o.y()*d.x())
                    + E*(o.x()*d.z() + o.z()*d.x())
                    + F*(o.y()*d.z() + o.z()*d.y())
                    + G*d.x() + H*d.y() + I*d.z();

            float c = A*o.x()*o.x() + B*o.y()*o.y() + C*o.z()*o.z()
                    + D*o.x()*o.y() + E*o.x()*o.z() + F*o.y()*o.z()
                    + G*o.x() + H*o.y() + I*o.z() + J;

            auto check_t = [&](float t) -> bool {
                if (!ray_t.surrounds(t)) return false;
                point3 p = r.at(t);
                if (!bbox.x.contains(p.x()) || !bbox.y.contains(p.y()) || !bbox.z.contains(p.z()))
                    return false;
                rec.t = t;
                rec.p = p;
                vec3 grad(
                    2.0f*A*p.x() + D*p.y() + E*p.z() + G,
                    2.0f*B*p.y() + D*p.x() + F*p.z() + H,
                    2.0f*C*p.z() + E*p.x() + F*p.y() + I
                );
                rec.set_face_normal(r, unit_vector(grad));
                rec.u = 0.5f + std::atan2(p.z(), p.x()) / (2.0f * pi);
                rec.v = 0.5f;
                rec.mat = mat;
                return true;
            };

            if (std::fabs(a) < 1e-8f) {
                if (std::fabs(b) < 1e-8f) return false;
                return check_t(-c / b);
            }

            float disc = b * b - 4.0f * a * c;
            if (disc < 0.0f) return false;

            float sqrtd = std::sqrt(disc);
            float t0 = (-b - sqrtd) / (2.0f * a);
            float t1 = (-b + sqrtd) / (2.0f * a);
            if (t0 > t1) std::swap(t0, t1);

            if (check_t(t0)) return true;
            return check_t(t1);
        }

        aabb bounding_box() const override { return bbox; }

    private:
        float A, B, C, D, E, F, G, H, I, J;
        aabb bbox;
        shared_ptr<material> mat;
};

#endif
