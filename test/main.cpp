#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <vector>

#include "camera/Camera.hpp"
#include "renderer/Renderer.hpp"
#include "renderer/shader/Shader.hpp"
#include "renderer/shapes/Shapes.hpp"
#include "window/Window.hpp"

int main()
{
    // const int width = 1920;
    // const int height = 1080;

    const int width = 1080;
    const int height = 720;

    engine::Window window(width, height, "test");
    glEnable(GL_DEPTH_TEST);

    engine::Shader cubes_shader("test/cube.vert", "test/cube.frag");
    engine::Shader light_shader("test/cube.vert", "test/light.frag");

    engine::Material cube_material{.shader = &cubes_shader, .color = {0.51f, 0.35f, 1.0f}};
    engine::Material light_material{.shader = &light_shader, .color = {1.0f, 1.0f, 1.0f}};

    engine::Mesh cube = engine::shape::make_cube();

    engine::Camera::InitialState st = {.pos = glm::vec3(0.0f, 0.0f, 20.0f), .yaw = 0, .pitch = 0};
    engine::Camera camera(st, 60.0, 7.0, 45.0, 0.1, 100.0);

    engine::Renderer renderer;

    const std::vector<engine::Light> lights = {
        {{6.0f, 6.0f, 6.0f}, {1.0f, 0.5f, 0.5f}},
        {{-6.0f, -6.0f, -6.0f}, {0.5f, 0.5f, 1.0f}},
    };
    const std::vector<glm::vec3> cube_positions = {
        {3.0f, 3.0f, 3.0f},
        {-3.0f, -3.0f, 0.0f},
        {0.0f, 0.0f, 0.0f},
    };

    double last_time = glfwGetTime();
    while (not window.should_close() and not window.input().down(GLFW_KEY_ESCAPE))
    {
        double now = glfwGetTime();
        float dt = (float)(now - last_time);
        last_time = now;

        window.poll_events();
        camera.update(window.input(), dt);

        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        for (const auto &[pos, color] : lights)
        {
            renderer.submit(cube, light_material, glm::translate(glm::mat4(1.0f), pos));
        }
        for (const glm::vec3 &pos : cube_positions)
        {
            renderer.submit(cube, cube_material, glm::translate(glm::mat4(1.0f), pos));
        }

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
