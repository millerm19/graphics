#ifndef OBJ_LOADER_H
#define OBJ_LOADER_H

#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <stdexcept>

#include "objects/triangle.h"

inline int resolve_obj_index(int index, size_t count) {
    if (index > 0) {
        index -= 1;
    } else {
        index = static_cast<int>(count) + index;
    }
    if (index < 0 || index >= static_cast<int>(count)) {
        throw std::runtime_error("Invalid OBJ index");
    }
    return index;
}

inline void load_obj(
    const std::string& filename,
    hittable_list& world,
    shared_ptr<material> mat,
    const point3& position = point3(0, 0, 0),
    double scale = 1.0
) {
    std::ifstream file(filename);

    if (!file) {
        throw std::runtime_error("Could not open OBJ file: " + filename);
    }

    std::vector<point3> vertices;
    std::vector<vec3> texcoords;
    std::vector<vec3> normals;
    std::string line;

    while (std::getline(file, line)) {
        std::istringstream stream(line);
        std::string type;
        stream >> type;

        if (type == "v") {
            double x, y, z;
            if (stream >> x >> y >> z) {
                vertices.push_back(point3(
                    x * scale + position.x(),
                    y * scale + position.y(),
                    z * scale + position.z()
                ));
            }
        } else if (type == "vt") {
            double u, v;
            if (stream >> u >> v) {
                texcoords.push_back(vec3(u, v, 0));
            }
        } else if (type == "vn") {
            double nx, ny, nz;
            if (stream >> nx >> ny >> nz) {
                normals.push_back(unit_vector(vec3(nx, ny, nz)));
            }
        } else if (type == "f") {
            struct face_vertex {
                int v = -1;
                int vt = -1;
                int vn = -1;
            };
            std::vector<face_vertex> face_verts;
            std::string token;

            while (stream >> token) {
                face_vertex fv;
                size_t first_slash = token.find('/');
                if (first_slash == std::string::npos) {
                    fv.v = resolve_obj_index(std::stoi(token), vertices.size());
                } else {
                    fv.v = resolve_obj_index(std::stoi(token.substr(0, first_slash)), vertices.size());
                    size_t second_slash = token.find('/', first_slash + 1);
                    if (second_slash == std::string::npos) {
                        std::string vt_str = token.substr(first_slash + 1);
                        if (!vt_str.empty()) {
                            fv.vt = resolve_obj_index(std::stoi(vt_str), texcoords.size());
                        }
                    } else {
                        std::string vt_str = token.substr(first_slash + 1, second_slash - first_slash - 1);
                        std::string vn_str = token.substr(second_slash + 1);
                        if (!vt_str.empty()) {
                            fv.vt = resolve_obj_index(std::stoi(vt_str), texcoords.size());
                        }
                        if (!vn_str.empty()) {
                            fv.vn = resolve_obj_index(std::stoi(vn_str), normals.size());
                        }
                    }
                }
                face_verts.push_back(fv);
            }

            for (size_t i = 1; i + 1 < face_verts.size(); ++i) {
                const auto& f0 = face_verts[0];
                const auto& f1 = face_verts[i];
                const auto& f2 = face_verts[i + 1];

                bool has_uv = (f0.vt >= 0 && f1.vt >= 0 && f2.vt >= 0);
                bool has_n  = (f0.vn >= 0 && f1.vn >= 0 && f2.vn >= 0);

                vec3 uv0 = has_uv ? texcoords[f0.vt] : vec3(0, 0, 0);
                vec3 uv1 = has_uv ? texcoords[f1.vt] : vec3(0, 0, 0);
                vec3 uv2 = has_uv ? texcoords[f2.vt] : vec3(0, 0, 0);

                vec3 n0 = has_n ? normals[f0.vn] : vec3(0, 0, 0);
                vec3 n1 = has_n ? normals[f1.vn] : vec3(0, 0, 0);
                vec3 n2 = has_n ? normals[f2.vn] : vec3(0, 0, 0);

                world.add(std::make_shared<triangle>(
                    vertices[f0.v], vertices[f1.v], vertices[f2.v],
                    n0, n1, n2,
                    uv0, uv1, uv2,
                    mat,
                    has_n,
                    has_uv
                ));
            }
        }
    }
}

#endif
