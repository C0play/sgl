#include <algorithm>
#include <cstdlib>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/trigonometric.hpp>
#include <vector>

#include "camera/Camera.hpp"
#include "renderer/Renderer.hpp"
#include "renderer/mesh/Mesh.hpp"
#include "renderer/shader/Shader.hpp"
#include "renderer/shapes/Shapes.hpp"
#include "window/Window.hpp"

struct Object
{
    const engine::Mesh &mesh;
    const engine::Shader &shader;
    const engine::Material &material;
    glm::mat4 model;
};

int main()
{
    // const int width = 1920;
    // const int height = 1080;

    const int width = 1080;
    const int height = 720;

    engine::Window window(width, height, "test");
    glEnable(GL_DEPTH_TEST);

    engine::Camera camera(
        {.pos = glm::vec3(0.0f, 0.0f, 20.0f), .yaw = 0, .pitch = 0},
        60.0,
        7.0,
        45.0,
        0.1,
        100.0
    );

    engine::Renderer renderer;

    engine::Shader cubes_shader("test/cube.vert", "test/cube.frag");
    engine::Shader light_shader("test/cube.vert", "test/light.frag");

    std::vector<engine::Material> cube_material = {
        {.color = {0.51f, 0.35f, 1.0f}},
        {.color = {0.61f, 0.35f, 0.9f}},
        {.color = {0.51f, 0.15f, 1.0f}},
        {.color = {0.51f, 0.44f, 0.4f}},
    };
    engine::Material light_material{.color = {1.0f, 1.0f, 1.0f}};

    engine::Mesh cube_mesh = engine::shape::make_cube();
    engine::Mesh light_mesh = engine::shape::make_sphere(32, 64);

    std::vector<engine::Light> lights = {
        {{0.0f, 0.0f, 0.0f}, light_material.color},
    };
    std::vector<glm::vec3> cube_positions =
        {{3.0f, 3.0f, 3.0f}, {-3.0f, -3.0f, 0.0f}, {6.0f, 6.0f, 6.0f}, {-6.0f, -6.0f, -6.0f}};

    const glm::vec3 rand_vec = {
        (float)rand() / (float)RAND_MAX,
        (float)rand() / (float)RAND_MAX,
        (float)rand() / (float)RAND_MAX,
    };
    const glm::vec3 axis_0 = glm::normalize(glm::cross(cube_positions[0], rand_vec));

    std::vector<Object> objects;

    for (int i = 0; i < std::min(cube_material.size(), cube_positions.size()); i++)
    {
        objects.push_back({
            .mesh = cube_mesh,
            .shader = cubes_shader,
            .material = cube_material[i],
            .model = glm::translate(glm::mat4(1.0f), cube_positions[i]),
        });
    }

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
            renderer.submit(
                light_mesh,
                light_material,
                light_shader,
                glm::translate(glm::mat4(1.0f), pos)
            );
        }

        for (auto &object : objects)
        {
            object.model =
                glm::rotate(glm::mat4(1.0f), glm::radians(30.0f * dt), axis_0) * object.model;
            renderer.submit(object.mesh, object.material, object.shader, object.model);
        }

        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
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
