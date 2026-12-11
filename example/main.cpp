#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <vector>

#include "camera/Camera.hpp"
#include "camera/Controller.hpp"
#include "renderer/Renderer.hpp"
#include "renderer/object/Mesh.hpp"
#include "renderer/shader/Shader.hpp"
#include "renderer/shapes/Shapes.hpp"
#include "window/Window.hpp"

struct Object {
    const engine::asset::Mesh &mesh;
    const engine::asset::Shader &shader;
    const engine::asset::Material &material;
    glm::mat4 model;
};

glm::vec3 rand_vec();

int main()
{
    const int width = 1080;
    const int height = 720;

    engine::window::Window window(width, height, "test");

    engine::camera::Camera camera({
        .position = {0.0f, 0.0f, 140.0f},
        .fov = 60.0f,
        .near_plane = 0.1f,
        .far_plane = 10000.0f,
    });
    engine::camera::controller::Controller camera_controller({
        .move_speed = 35.0f,
        .turn_speed = 45.0f,
    });

    engine::renderer::Renderer renderer;

    engine::asset::Shader default_shader(
        {
            .path = "example/shaders/default.vert",
        },
        {
            .path = "example/shaders/default.frag",
            .defines = {engine::shader::Define("MAX_LIGHTS", 16)},
        }
    );
    engine::asset::Shader light_shader(
        {.path = "example/shaders/default.vert"},
        {.path = "example/shaders/light.frag"}
    );
    engine::asset::Shader ui_shader(
        {.path = "example/shaders/ui.vert"},
        {.path = "example/shaders/ui.frag"}
    );

    engine::renderer::ui::Renderer ui_renderer(ui_shader);

    std::vector<engine::asset::Material> cube_material = {
        {.color = {0.05, 0.54, 1, 1}},
        {.color = {0.05, 0.54, 1, 1}},
        {.color = {0.05, 0.54, 1, 1}},
        {.color = {0.05, 0.54, 1, 0.5}},
    };
    engine::asset::Material light_material{.color = {1.0f, 1.0f, 1.0f, 1.0f}};

    engine::asset::Mesh cube = engine::asset::shape::make_cube();
    engine::asset::Mesh sphere = engine::asset::shape::make_sphere(32, 64);

    std::vector<engine::asset::light::Point> point_lights = {
        {
            .pos = {0.0f, 0.0f, 0.0f},
            .color = glm::vec3(light_material.color),
            .linear = 0.007,
            .quadratic = 0.0002,
        },
    };

    std::vector<engine::asset::light::Directional> dir_lights = {
        {
            .direction = {0.0f, 0.0f, -1.0f},
            .color = {0.0f, 0.1f, 0.0f},
        },
    };

    std::vector<engine::asset::light::Spot> spot_lights = {
        {
            .pos = {0.0f, 0.0f, 0.0f},
            .direction = camera.get_forward(),
            .color = {1.0f, 1.0f, 1.0f},
            .linear = 0.22,
            .quadratic = 0.20,
            .inner_cutoff = glm::cos(glm::radians(8.0f)),
            .outer_cutoff = glm::cos(glm::radians(10.0f)),
        },
    };

    const float D = 25.0f;
    std::vector<glm::vec3> cube_positions = {
        {D, D, D},
        {2.0f * D, 2.0f * D, 2.0f * D},
        {3.0f * D, 3.0f * D, 3.0f * D},
        {-4.0f * D, -4.0f * D, -4.0f * D}
    };

    std::vector<glm::vec3> axis;
    for (auto &pos : cube_positions)
    {
        axis.push_back(glm::normalize(glm::cross(pos, rand_vec())));
    }

    std::vector<Object> objects;

    for (size_t i = 0; i < std::min(cube_material.size(), cube_positions.size()); i++)
    {
        objects.push_back({
            .mesh = sphere,
            .shader = default_shader,
            .material = cube_material[i],
            .model = glm::scale(
                glm::translate(glm::mat4(1.0f), cube_positions[i]),
                glm::vec3(1.0f + pow(1.015, glm::length(cube_positions[i])))
            ),
        });
    }

    double last_time = glfwGetTime();
    while (not(window.should_close() or window.input().pressed(GLFW_KEY_ESCAPE)))
    {
        double now = glfwGetTime();
        float dt = (float)(now - last_time);
        last_time = now;

        window.poll_events();

        if (window.input().pressed(GLFW_KEY_TAB))
            window.set_capture_cursor(not window.is_cursor_captured());

        if (window.is_cursor_captured())
            camera_controller.update_mouse(camera, window.input(), dt);
        camera_controller.update_keyboard(camera, window.input(), dt);

        spot_lights[0].pos = camera.get_position();
        spot_lights[0].direction = camera.get_forward();

        for (int i = 0; i < 3; i++)
        {
            objects[i].model =
                glm::rotate(glm::mat4(1.0f), glm::radians(30.0f * dt), axis[i]) * objects[i].model;
        }

        for (auto &[pos, color, linear, quadratic] : point_lights)
        {
            renderer.submit(
                sphere,
                light_material,
                light_shader,
                glm::translate(glm::scale(glm::mat4(1.0f), glm::vec3(D)), glm::vec3(pos))
            );
        }

        for (auto &object : objects)
        {
            renderer.submit(object.mesh, object.material, object.shader, object.model);
        }

        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);

        renderer.draw({
            .view_projection = camera.get_projection(window.get_aspect()) * camera.get_view(),
            .camera_pos = camera.get_position(),
            // .dir_lights = dir_lights,
            .point_lights = point_lights,
            .spot_lights = spot_lights,
            .time = (float)now,
        });

        ui_renderer.submit(
            engine::renderer::ui::element::RectangleRounded,
            {20.0f, 20.0f},
            {220.0f, 28.0f},
            10.0f,
            {0.08f, 0.08f, 0.12f, 0.75f}
        );
        ui_renderer.submit(
            engine::renderer::ui::element::RectangleRounded,
            {24.0f, 24.0f},
            {212.0f * (0.5f + 0.5f * std::sin((float)now)), 20.0f},
            7.0f,
            {0.2f, 0.85f, 0.45f, 1.0f}
        );

        ui_renderer.draw((float)width, (float)height);

        window.swap_buffers();
    }

    return 0;
}

glm::vec3 rand_vec()
{
    return glm::vec3(
        (float)rand() / (float)RAND_MAX,
        (float)rand() / (float)RAND_MAX,
        (float)rand() / (float)RAND_MAX
    );
}
