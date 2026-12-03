#include <cmath>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/scalar_constants.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/ext/vector_float4.hpp>
#include <glm/trigonometric.hpp>
#include <vector>

#include "camera/Camera.hpp"
#include "renderer/Renderer.hpp"
#include "renderer/mesh/Mesh.hpp"
#include "renderer/shader/Shader.hpp"
#include "renderer/shapes/Shapes.hpp"
#include "window/Window.hpp"

struct Planet
{
    engine::Material material;
    float radius;
    float orbit_radius;
    float angle;         // current orbital angle [rad]
    float angular_speed; // Kepler's 3rd law: omega = sqrt(mu / r^3) [rad/s]
    glm::mat4 orbit_plane;

    glm::mat4 compute_model() const
    {
        const glm::vec3 local_pos(
            orbit_radius * std::cos(angle),
            0.0f,
            -orbit_radius * std::sin(angle)
        );
        const glm::vec3 world_pos = glm::vec3(orbit_plane * glm::vec4(local_pos, 1.0f));
        return glm::scale(glm::translate(glm::mat4(1.0f), world_pos), glm::vec3(radius));
    }
};

Planet make_planet(
    engine::Material material,
    float radius,
    float orbit_radius,
    float inclination_deg,
    float ascending_node_deg,
    float initial_angle_deg,
    float gravitational_param
)
{
    // Kepler's 3rd law: T^2 ~ r^3  =>  omega = sqrt(mu / r^3)
    const float angular_speed =
        std::sqrt(gravitational_param / (orbit_radius * orbit_radius * orbit_radius));

    const glm::mat4 orbit_plane =
        glm::rotate(
            glm::mat4(1.0f),
            glm::radians(ascending_node_deg),
            glm::vec3(0.0f, 1.0f, 0.0f)
        ) *
        glm::rotate(glm::mat4(1.0f), glm::radians(inclination_deg), glm::vec3(1.0f, 0.0f, 0.0f));

    return {
        .material = material,
        .radius = radius,
        .orbit_radius = orbit_radius,
        .angle = glm::radians(initial_angle_deg),
        .angular_speed = angular_speed,
        .orbit_plane = orbit_plane,
    };
}

int main()
{
    const int width = 1080;
    const int height = 720;

    engine::Window window(width, height, "Solar System");
    glEnable(GL_DEPTH_TEST);

    const glm::vec3 camera_pos(0.0f, 38.0f, 92.0f);
    const float camera_pitch = -std::atan2(camera_pos.y, camera_pos.z);

    engine::Camera camera(
        {.pos = camera_pos, .yaw = 0.0f, .pitch = camera_pitch},
        60.0f,
        20.0f,
        45.0f,
        0.1f,
        500.0f
    );

    engine::Renderer renderer;

    engine::Shader planet_shader("test/cube.vert", "test/cube.frag");
    engine::Shader star_shader("test/cube.vert", "test/light.frag");

    engine::Mesh sphere_mesh = engine::shape::make_sphere(32, 64);

    const float star_radius = 6.0f;
    engine::Material star_material{.color = {1.0f, 0.95f, 0.95f}};

    std::vector<engine::Light> lights = {
        {{0.0f, 0.0f, 0.0f}, star_material.color},
    };

    // Gravitational parameter mu = G * M (in scene units) controlling Keplerian orbital speeds
    const float gravitational_param = 1500.0f;

    // Each planet has its own orbital plane tilted by <= 7.0 deg from the XZ ecliptic,
    // guaranteeing the dihedral angle between any two orbital planes is <= 14.0 deg (<= 15 deg).
    std::vector<Planet> planets = {
        // Mercury
        make_planet(
            {.color = {0.62f, 0.58f, 0.55f}, .shininess = 0.08f},
            1.0f,
            11.0f,
            7.0f,
            30.0f,
            20.0f,
            gravitational_param
        ),
        // Venus
        make_planet(
            {.color = {0.88f, 0.75f, 0.48f}, .shininess = 0.12f},
            1.3f,
            15.5f,
            4.5f,
            140.0f,
            135.0f,
            gravitational_param
        ),
        // Earth
        make_planet(
            {.color = {0.22f, 0.48f, 0.88f}, .shininess = 0.35f},
            1.35f,
            20.5f,
            0.0f,
            0.0f,
            240.0f,
            gravitational_param
        ),
        // Mars
        make_planet(
            {.color = {0.82f, 0.36f, 0.22f}, .shininess = 0.1f},
            1.12f,
            26.0f,
            5.5f,
            215.0f,
            55.0f,
            gravitational_param
        ),
        // Jupiter
        make_planet(
            {.color = {0.84f, 0.68f, 0.50f}, .shininess = 0.1f},
            2.6f,
            35.5f,
            3.0f,
            95.0f,
            310.0f,
            gravitational_param
        ),
        // Saturn
        make_planet(
            {.color = {0.88f, 0.80f, 0.56f}, .shininess = 0.1f},
            2.25f,
            46.0f,
            6.0f,
            290.0f,
            165.0f,
            gravitational_param
        ),
        // Uranus
        make_planet(
            {.color = {0.50f, 0.80f, 0.86f}, .shininess = 0.15f},
            1.75f,
            56.5f,
            6.5f,
            175.0f,
            85.0f,
            gravitational_param
        ),
        // Neptune
        make_planet(
            {.color = {0.24f, 0.38f, 0.86f}, .shininess = 0.15f},
            1.7f,
            67.0f,
            4.0f,
            350.0f,
            210.0f,
            gravitational_param
        ),
    };

    const float two_pi = glm::two_pi<float>();
    double last_time = glfwGetTime();
    while (not window.should_close() and not window.input().down(GLFW_KEY_ESCAPE))
    {
        double now = glfwGetTime();
        float dt = (float)(now - last_time);
        last_time = now;

        window.poll_events();
        camera.update(window.input(), dt);

        for (auto &[pos, color] : lights)
        {
            const glm::mat4 star_model =
                glm::scale(glm::translate(glm::mat4(1.0f), pos), glm::vec3(star_radius));
            renderer.submit(sphere_mesh, star_material, star_shader, star_model);
        }

        for (auto &planet : planets)
        {
            planet.angle += planet.angular_speed * dt;
            if (planet.angle >= two_pi)
                planet.angle -= two_pi;

            renderer.submit(sphere_mesh, planet.material, planet_shader, planet.compute_model());
        }

        glClearColor(0.02f, 0.02f, 0.05f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        renderer.draw({
            .view_projection = camera.get_perspective(window.get_aspect()) * camera.get_view(),
            .camera_pos = glm::vec3(camera.get_model()[3]),
            .lights = lights,
            .time = (float)now,
        });

        window.swap_buffers();
    }

    return 0;
}
