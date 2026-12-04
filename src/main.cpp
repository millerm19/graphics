#include "core/rtweekend.h"

#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION

#include <chrono>
#include <iostream>
#include <string>

#include "core/camera.h"
#include "objects/hittable_list.h"
#include "helper/obj_loader.h"
#include "helper/texture.h"
#include "objects/bvh.h"
#include "objects/sphere.h"
#include "objects/triangle.h"
#include "objects/quad.h"
#include "objects/quadric.h"
#include "objects/constant_medium.h"
#include "objects/instance.h"

void configure_1080p(camera& cam, int spp = 32, int depth = 16) {
    cam.aspect_ratio = 16.0f / 9.0f;
    cam.image_width = 1920;
    cam.samples_per_pixel = spp;
    cam.max_depth = depth;
}

void build_quads_scene(hittable_list& world, camera& cam) {
    auto tex_dirt   = make_shared<image_texture>("assets/textures/dirt.png");
    auto tex_cobble = make_shared<image_texture>("assets/textures/cobblestone.png");
    auto tex_quartz = make_shared<image_texture>("assets/textures/quartz.png");

    auto mat_dirt   = make_shared<lambertian>(tex_dirt);
    auto mat_cobble = make_shared<lambertian>(tex_cobble);
    auto mat_quartz = make_shared<lambertian>(tex_quartz);
    auto mat_light  = make_shared<diffuse_light>(color(4.0f, 4.0f, 4.0f));

    world.add(make_shared<quad>(point3(-10, 0, -10), vec3(20, 0, 0), vec3(0, 0, 20), mat_cobble));
    world.add(make_shared<quad>(point3(-2, 4.5f, -2), vec3(4, 0, 0), vec3(0, 0, 4), mat_light));

    world.add(make_shared<quad>(point3(-3.5f, 0.2f, -3.5f), vec3(2.0f, 0, 0), vec3(0, 2.0f, 0), mat_dirt));
    world.add(make_shared<quad>(point3(-1.0f, 0.2f, -3.5f), vec3(2.0f, 0, 0), vec3(0, 2.0f, 0), mat_quartz));
    world.add(make_shared<quad>(point3(1.5f, 0.2f, -3.5f), vec3(2.0f, 0, 0), vec3(0, 2.0f, 0), mat_cobble));

    shared_ptr<hittable> b1 = box(point3(0, 0, 0), point3(1, 1, 1), mat_dirt);
    b1 = make_shared<rotate_y>(b1, 25.0f);
    b1 = make_shared<translate>(b1, vec3(-2.2f, 0.0f, -1.2f));
    world.add(b1);

    shared_ptr<hittable> b2 = box(point3(0, 0, 0), point3(1, 1, 1), mat_quartz);
    b2 = make_shared<rotate_y>(b2, -20.0f);
    b2 = make_shared<translate>(b2, vec3(1.2f, 0.0f, -1.2f));
    world.add(b2);

    configure_1080p(cam, 32, 16);
    cam.vfov = 50;
    cam.lookfrom = point3(0.0f, 2.0f, 4.5f);
    cam.lookat = point3(0.0f, 1.0f, -2.0f);
    cam.vup = vec3(0, 1, 0);
}

void build_quadrics_scene(hittable_list& world, camera& cam) {
    auto tex_cobble = make_shared<image_texture>("assets/textures/cobblestone.png");
    auto mat_ground = make_shared<lambertian>(tex_cobble);
    auto mat_glass  = make_shared<dielectric>(1.5f);
    auto mat_metal  = make_shared<metal>(color(0.85f, 0.85f, 0.9f), 0.05f);
    auto mat_brdf   = make_shared<cook_torrance>(color(0.85f, 0.35f, 0.2f), 0.25f, 0.8f);
    auto mat_light  = make_shared<diffuse_light>(color(4.0f, 4.0f, 4.0f));

    world.add(make_shared<quad>(point3(-10, 0, -10), vec3(20, 0, 0), vec3(0, 0, 20), mat_ground));
    world.add(make_shared<sphere>(point3(0.0f, 4.0f, -1.0f), 0.8f, mat_light));

    world.add(quadric::ellipsoid(point3(-2.0f, 0.9f, -2.0f), vec3(0.6f, 0.9f, 0.6f), mat_glass));
    world.add(quadric::cylinder_y(point3(0.0f, 0.9f, -2.0f), 0.5f, 1.8f, mat_metal));
    world.add(quadric::cone_y(point3(2.0f, 1.8f, -2.0f), 0.45f, 1.8f, mat_brdf));

    configure_1080p(cam, 32, 16);
    cam.vfov = 50;
    cam.lookfrom = point3(0.0f, 1.8f, 3.5f);
    cam.lookat = point3(0.0f, 0.9f, -2.0f);
    cam.vup = vec3(0, 1, 0);
}

void build_materials_scene(hittable_list& world, camera& cam) {
    auto tex_quartz = make_shared<image_texture>("assets/textures/quartz.png");
    auto mat_ground = make_shared<lambertian>(color(0.4f, 0.4f, 0.45f));

    auto mat_lamb_solid = make_shared<lambertian>(color(0.2f, 0.5f, 0.8f));
    auto mat_lamb_tex   = make_shared<lambertian>(tex_quartz);
    auto mat_metal_0    = make_shared<metal>(color(0.85f, 0.85f, 0.85f), 0.0f);
    auto mat_metal_fuzz = make_shared<metal>(color(0.85f, 0.65f, 0.25f), 0.35f);
    auto mat_glass      = make_shared<dielectric>(1.5f);
    auto mat_light      = make_shared<diffuse_light>(color(4.0f, 3.8f, 3.2f));
    auto mat_brdf_rough = make_shared<cook_torrance>(color(0.8f, 0.2f, 0.2f), 0.45f, 0.2f);
    auto mat_brdf_metal = make_shared<cook_torrance>(color(0.9f, 0.7f, 0.3f), 0.15f, 0.95f);

    world.add(make_shared<sphere>(point3(0, -100.0f, 0), 100.0f, mat_ground));

    world.add(make_shared<sphere>(point3(-3.0f, 0.5f, -3.0f), 0.5f, mat_lamb_solid));
    world.add(make_shared<sphere>(point3(-1.8f, 0.5f, -3.0f), 0.5f, mat_lamb_tex));
    world.add(make_shared<sphere>(point3(-0.6f, 0.5f, -3.0f), 0.5f, mat_metal_0));
    world.add(make_shared<sphere>(point3( 0.6f, 0.5f, -3.0f), 0.5f, mat_metal_fuzz));
    world.add(make_shared<sphere>(point3( 1.8f, 0.5f, -3.0f), 0.5f, mat_glass));
    world.add(make_shared<sphere>(point3( 3.0f, 0.5f, -3.0f), 0.5f, mat_light));
    world.add(make_shared<sphere>(point3(-0.7f, 0.5f, -1.6f), 0.5f, mat_brdf_rough));
    world.add(make_shared<sphere>(point3( 0.7f, 0.5f, -1.6f), 0.5f, mat_brdf_metal));

    configure_1080p(cam, 32, 16);
    cam.vfov = 50;
    cam.lookfrom = point3(0.0f, 2.2f, 3.5f);
    cam.lookat = point3(0.0f, 0.5f, -2.5f);
    cam.vup = vec3(0, 1, 0);
}

void build_brdf_scene(hittable_list& world, camera& cam) {
    auto mat_ground = make_shared<lambertian>(color(0.35f, 0.35f, 0.38f));
    auto mat_light  = make_shared<diffuse_light>(color(6.0f, 5.8f, 5.5f));

    world.add(make_shared<quad>(point3(-10, 0, -10), vec3(20, 0, 0), vec3(0, 0, 20), mat_ground));
    world.add(make_shared<quad>(point3(-2.5f, 4.5f, -2.5f), vec3(5.0f, 0, 0), vec3(0, 0, 4.0f), mat_light));

    float roughness_vals[4] = { 0.05f, 0.25f, 0.55f, 0.85f };
    for (int i = 0; i < 4; ++i) {
        float x = -2.25f + i * 1.5f;
        auto mat_nonmetal = make_shared<cook_torrance>(color(0.75f, 0.15f, 0.15f), roughness_vals[i], 0.0f);
        auto mat_metallic = make_shared<cook_torrance>(color(0.95f, 0.75f, 0.35f), roughness_vals[i], 1.0f);

        world.add(make_shared<sphere>(point3(x, 0.55f, -1.2f), 0.55f, mat_nonmetal));
        world.add(make_shared<sphere>(point3(x, 0.55f, -2.8f), 0.55f, mat_metallic));
    }

    configure_1080p(cam, 48, 16);
    cam.vfov = 45;
    cam.lookfrom = point3(0.0f, 2.6f, 3.2f);
    cam.lookat = point3(0.0f, 0.6f, -2.0f);
    cam.vup = vec3(0, 1, 0);
}

void build_volumes_scene(hittable_list& world, camera& cam) {
    auto tex_cobble = make_shared<image_texture>("assets/textures/cobblestone.png");
    auto mat_ground = make_shared<lambertian>(tex_cobble);
    auto mat_light  = make_shared<diffuse_light>(color(6.0f, 5.8f, 5.2f));
    auto mat_dummy  = make_shared<dielectric>(1.5f);
    auto mat_glass  = make_shared<dielectric>(1.5f);

    world.add(make_shared<quad>(point3(-12, 0, -12), vec3(24, 0, 0), vec3(0, 0, 24), mat_ground));
    world.add(make_shared<quad>(point3(-2.5f, 5.0f, -3.5f), vec3(5.0f, 0, 0), vec3(0, 0, 4.0f), mat_light));

    // Cloud cluster (3 overlapping isotropic volume spheres)
    world.add(make_shared<constant_medium>(make_shared<sphere>(point3(-2.0f, 1.3f, -2.5f), 0.9f, mat_dummy), 0.8f, color(0.95f, 0.95f, 1.0f)));
    world.add(make_shared<constant_medium>(make_shared<sphere>(point3(-1.1f, 1.6f, -2.4f), 1.0f, mat_dummy), 0.8f, color(0.95f, 0.95f, 1.0f)));
    world.add(make_shared<constant_medium>(make_shared<sphere>(point3(-0.3f, 1.2f, -2.6f), 0.8f, mat_dummy), 0.8f, color(0.95f, 0.95f, 1.0f)));

    // Warm smoke box
    auto smoke_box = box(point3(0.8f, 0.0f, -3.2f), point3(2.6f, 1.8f, -1.4f), mat_dummy);
    world.add(make_shared<constant_medium>(smoke_box, 0.7f, color(0.95f, 0.65f, 0.4f)));

    // Solid glass sphere in front for contrast
    world.add(make_shared<sphere>(point3(0.0f, 0.55f, -0.8f), 0.55f, mat_glass));

    configure_1080p(cam, 64, 16);
    cam.use_sky_gradient = false;
    cam.background = color(0.05f, 0.06f, 0.1f);
    cam.vfov = 50;
    cam.lookfrom = point3(0.0f, 2.0f, 3.8f);
    cam.lookat = point3(0.0f, 1.1f, -2.2f);
    cam.vup = vec3(0, 1, 0);
}

void build_camera_scene(hittable_list& world, camera& cam, bool dof_mode) {
    auto tex_dirt   = make_shared<image_texture>("assets/textures/dirt.png");
    auto tex_quartz = make_shared<image_texture>("assets/textures/quartz.png");

    world.add(make_shared<sphere>(point3(0, -100.0f, 0), 100.0f, make_shared<lambertian>(tex_dirt)));
    world.add(make_shared<sphere>(point3(-1.2f, 0.6f, -1.0f), 0.6f, make_shared<lambertian>(tex_quartz)));
    world.add(make_shared<sphere>(point3(0.0f, 0.6f, -3.0f), 0.6f, make_shared<dielectric>(1.5f)));
    world.add(make_shared<sphere>(point3(1.2f, 0.6f, -5.0f), 0.6f, make_shared<metal>(color(0.85f, 0.7f, 0.3f), 0.05f)));

    configure_1080p(cam, 48, 16);
    cam.vup = vec3(0, 1, 0);

    if (dof_mode) {
        cam.vfov = 28;
        cam.lookfrom = point3(0.0f, 1.0f, 1.5f);
        cam.lookat = point3(0.0f, 0.6f, -3.0f);
        cam.defocus_angle = 3.5f;
        cam.focus_dist = 4.5f;
    } else {
        cam.vfov = 95;
        cam.lookfrom = point3(0.0f, 3.5f, 2.5f);
        cam.lookat = point3(0.0f, 0.5f, -3.0f);
        cam.defocus_angle = 0.0f;
    }
}

void build_motion_scene(hittable_list& world, camera& cam) {
    auto mat_ground = make_shared<lambertian>(color(0.4f, 0.4f, 0.4f));
    auto mat_s1 = make_shared<lambertian>(color(0.8f, 0.2f, 0.2f));
    auto mat_s2 = make_shared<metal>(color(0.8f, 0.8f, 0.9f), 0.05f);
    auto mat_s3 = make_shared<diffuse_light>(color(3.0f, 5.0f, 7.0f));

    world.add(make_shared<sphere>(point3(0, -100.0f, 0), 100.0f, mat_ground));
    world.add(make_shared<sphere>(point3(-1.8f, 0.5f, -2.5f), point3(-1.2f, 0.5f, -2.5f), 0.5f, mat_s1));
    world.add(make_shared<sphere>(point3(0.0f, 0.4f, -2.5f), point3(0.0f, 1.1f, -2.5f), 0.5f, mat_s2));
    world.add(make_shared<sphere>(point3(1.2f, 0.7f, -2.5f), point3(2.0f, 0.7f, -2.5f), 0.4f, mat_s3));

    configure_1080p(cam, 32, 16);
    cam.vfov = 50;
    cam.lookfrom = point3(0.0f, 1.5f, 3.0f);
    cam.lookat = point3(0.0f, 0.6f, -2.5f);
    cam.vup = vec3(0, 1, 0);
}

void build_perlin_scene(hittable_list& world, camera& cam) {
    auto mat_p1 = make_shared<lambertian>(make_shared<noise_texture>(1.5f));
    auto mat_p2 = make_shared<lambertian>(make_shared<noise_texture>(4.0f));
    auto mat_p3 = make_shared<lambertian>(make_shared<noise_texture>(8.0f));

    world.add(make_shared<sphere>(point3(0, -100.0f, 0), 100.0f, mat_p1));
    world.add(make_shared<sphere>(point3(-1.2f, 0.7f, -2.5f), 0.7f, mat_p2));
    world.add(make_shared<sphere>(point3(1.2f, 0.7f, -2.5f), 0.7f, mat_p3));

    configure_1080p(cam, 32, 16);
    cam.vfov = 50;
    cam.lookfrom = point3(0.0f, 1.6f, 3.0f);
    cam.lookat = point3(0.0f, 0.6f, -2.5f);
    cam.vup = vec3(0, 1, 0);
}

void build_mesh_scene(hittable_list& world, camera& cam) {
    auto tex_cobble = make_shared<image_texture>("assets/textures/cobblestone.png");
    auto mat_ground = make_shared<lambertian>(tex_cobble);
    auto mat_sofa   = make_shared<lambertian>(color(0.75f, 0.25f, 0.2f));
    auto mat_light  = make_shared<diffuse_light>(color(3.5f, 3.5f, 3.5f));

    world.add(make_shared<sphere>(point3(0.0f, -100.0f, 0.0f), 100.0f, mat_ground));
    world.add(make_shared<sphere>(point3(2.0f, 3.0f, 2.0f), 0.7f, mat_light));
    load_obj("assets/models/sofa.obj", world, mat_sofa, point3(0.0f, 0.0f, 0.0f), 1.0);

    configure_1080p(cam, 16, 8);
    cam.vfov = 50;
    cam.lookfrom = point3(2.5f, 1.5f, 3.5f);
    cam.lookat = point3(0.0f, 0.5f, 0.0f);
    cam.vup = vec3(0, 1, 0);
}

void build_smooth_scene(hittable_list& world, camera& cam) {
    auto mat_ground = make_shared<lambertian>(color(0.3f, 0.3f, 0.35f));
    auto mat_sofa   = make_shared<cook_torrance>(color(0.65f, 0.2f, 0.2f), 0.35f, 0.1f);
    auto mat_light  = make_shared<diffuse_light>(color(6.0f, 5.5f, 5.0f));

    world.add(make_shared<quad>(point3(-10, 0, -10), vec3(20, 0, 0), vec3(0, 0, 20), mat_ground));
    world.add(make_shared<sphere>(point3(-2.5f, 2.8f, 2.0f), 0.8f, mat_light));
    load_obj("assets/models/sofa.obj", world, mat_sofa, point3(0.0f, 0.0f, 0.0f), 1.0);

    configure_1080p(cam, 32, 12);
    cam.vfov = 40;
    cam.lookfrom = point3(1.8f, 1.2f, 2.4f);
    cam.lookat = point3(0.0f, 0.45f, 0.0f);
    cam.vup = vec3(0, 1, 0);
}

void build_brdf_dark_scene(hittable_list& world, camera& cam) {
    auto mat_floor = make_shared<cook_torrance>(color(0.18f, 0.18f, 0.22f), 0.25f, 0.2f);
    auto mat_warm  = make_shared<diffuse_light>(color(6.5f, 3.8f, 1.5f));
    auto mat_cool  = make_shared<diffuse_light>(color(1.5f, 4.5f, 7.0f));
    auto mat_top   = make_shared<diffuse_light>(color(4.0f, 4.0f, 4.2f));

    auto mat_gold  = make_shared<cook_torrance>(color(0.95f, 0.75f, 0.30f), 0.15f, 0.95f);
    auto mat_ruby  = make_shared<cook_torrance>(color(0.85f, 0.12f, 0.18f), 0.20f, 0.35f);
    auto mat_steel = make_shared<cook_torrance>(color(0.80f, 0.82f, 0.88f), 0.35f, 0.90f);
    auto mat_glass = make_shared<dielectric>(1.5f);

    world.add(make_shared<quad>(point3(-12, 0, -12), vec3(24, 0, 0), vec3(0, 0, 24), mat_floor));

    // Colored lights in the dark
    world.add(make_shared<sphere>(point3(-3.2f, 2.0f, -0.8f), 0.55f, mat_warm));
    world.add(make_shared<sphere>(point3( 3.2f, 2.0f, -0.8f), 0.55f, mat_cool));
    world.add(make_shared<quad>(point3(-1.5f, 4.2f, -3.5f), vec3(3.0f, 0, 0), vec3(0, 0, 1.2f), mat_top));

    // Hero BRDF objects
    world.add(make_shared<sphere>(point3(0.0f, 0.75f, -2.0f), 0.75f, mat_gold));
    world.add(make_shared<sphere>(point3(-1.6f, 0.55f, -1.6f), 0.55f, mat_glass));
    world.add(quadric::cylinder_y(point3(1.6f, 0.75f, -1.8f), 0.45f, 1.5f, mat_ruby));
    world.add(quadric::cone_y(point3(-0.8f, 1.5f, -3.2f), 0.42f, 1.5f, mat_steel));

    configure_1080p(cam, 64, 16);
    cam.use_sky_gradient = false;
    cam.background = color(0.01f, 0.01f, 0.015f);
    cam.vfov = 45;
    cam.lookfrom = point3(0.0f, 1.8f, 3.6f);
    cam.lookat = point3(0.0f, 0.75f, -2.0f);
    cam.vup = vec3(0, 1, 0);
}

void build_sofa_dark_scene(hittable_list& world, camera& cam) {
    auto mat_floor = make_shared<cook_torrance>(color(0.22f, 0.20f, 0.18f), 0.30f, 0.15f);
    auto mat_sofa  = make_shared<cook_torrance>(color(0.65f, 0.18f, 0.18f), 0.45f, 0.05f);
    auto mat_lamp  = make_shared<diffuse_light>(color(7.0f, 5.0f, 2.8f));
    auto mat_rim   = make_shared<diffuse_light>(color(2.0f, 3.5f, 6.0f));

    world.add(make_shared<quad>(point3(-10, 0, -10), vec3(20, 0, 0), vec3(0, 0, 20), mat_floor));
    world.add(make_shared<sphere>(point3(-2.2f, 2.0f, 1.5f), 0.45f, mat_lamp));
    world.add(make_shared<sphere>(point3( 2.5f, 2.4f, -2.2f), 0.55f, mat_rim));

    load_obj("assets/models/sofa.obj", world, mat_sofa, point3(0.0f, 0.0f, 0.0f), 1.0);

    configure_1080p(cam, 48, 12);
    cam.use_sky_gradient = false;
    cam.background = color(0.01f, 0.01f, 0.015f);
    cam.vfov = 42;
    cam.lookfrom = point3(2.2f, 1.3f, 2.8f);
    cam.lookat = point3(0.0f, 0.45f, 0.0f);
    cam.vup = vec3(0, 1, 0);
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cout << "Usage: render.exe <scene> <output.png> [benchmark]\n"
                  << "Scenes: quads, quadrics, materials, brdf, brdf_dark, volumes, camera_wide, camera_dof, motion, perlin, mesh, smooth, sofa_dark\n";
        return 1;
    }

    std::string scene_name = argv[1];
    std::string output_file = argv[2];
    bool run_bench = (argc >= 4 && (std::string(argv[3]) == "benchmark" || std::string(argv[3]) == "--benchmark" || std::string(argv[3]) == "1"));

    hittable_list world_no_bvh;
    camera cam;

    if (scene_name == "quads") build_quads_scene(world_no_bvh, cam);
    else if (scene_name == "quadrics") build_quadrics_scene(world_no_bvh, cam);
    else if (scene_name == "materials") build_materials_scene(world_no_bvh, cam);
    else if (scene_name == "brdf") build_brdf_scene(world_no_bvh, cam);
    else if (scene_name == "brdf_dark") build_brdf_dark_scene(world_no_bvh, cam);
    else if (scene_name == "volumes") build_volumes_scene(world_no_bvh, cam);
    else if (scene_name == "camera_wide") build_camera_scene(world_no_bvh, cam, false);
    else if (scene_name == "camera_dof") build_camera_scene(world_no_bvh, cam, true);
    else if (scene_name == "motion") build_motion_scene(world_no_bvh, cam);
    else if (scene_name == "perlin") build_perlin_scene(world_no_bvh, cam);
    else if (scene_name == "mesh") build_mesh_scene(world_no_bvh, cam);
    else if (scene_name == "smooth") build_smooth_scene(world_no_bvh, cam);
    else if (scene_name == "sofa_dark") build_sofa_dark_scene(world_no_bvh, cam);
    else {
        std::cerr << "Unknown scene: " << scene_name << "\n";
        return 1;
    }

    hittable_list world_bvh = hittable_list(make_shared<bvh_node>(world_no_bvh));

    if (run_bench) {
        auto bench = [&](const char* label, const hittable& w, bool parallel) {
            cam.parallel = parallel;
            auto t0 = std::chrono::high_resolution_clock::now();
            cam.render(w);
            auto t1 = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double> dt = t1 - t0;
            std::cout << label << ": " << dt.count() << "s\n";
        };
        std::cout << "=== Benchmark (" << scene_name << ", " << cam.image_width << "w, " << cam.samples_per_pixel << " spp) ===\n";
        bench("BVH + Parallel     ", world_bvh, true);
        bench("BVH + Single-thread", world_bvh, false);
        bench("No BVH + Parallel  ", world_no_bvh, true);
    }

    cam.parallel = true;
    auto start = std::chrono::high_resolution_clock::now();
    pixel_buffer buffer = cam.render(world_bvh);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    std::cout << "Rendered '" << scene_name << "' to " << output_file << " in " << elapsed.count() << "s\n";

    buffer.save_to_image(output_file.c_str());
    return 0;
}
