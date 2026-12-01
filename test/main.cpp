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
    engine::Shader light_shader("test/cube.vert", "test/white.frag");

    engine::Camera::InitialState st = {.pos = glm::vec3(0.0f, 0.0f, 20.0f), .yaw = 0, .pitch = 0};
    engine::Camera camera(st, 60.0, 4.0, 45.0, 0.1, 100.0);

    engine::Renderer renderer;
    int light_id =
        renderer.add(engine::shape::cube, light_shader, glm::mat4(1.0f), glm::mat4(1.0f));

    std::vector<glm::mat4> model_matrices = {
        glm::translate(glm::mat4(1.0f), glm::vec3(3.0f)),
        glm::translate(glm::mat4(1.0f), glm::vec3(-3.0f, -3.0f, 0)),
        glm::translate(glm::mat4(1.0f), glm::vec3(6.0f)),
        glm::translate(glm::mat4(1.0f), glm::vec3(-6.0f)),
    };
    // glm::mat3(glm::transpose(glm::inverse()))

    std::vector<glm::mat4> normal_matrices;
    for (const auto &mat : model_matrices)
    {
        normal_matrices.push_back(glm::transpose(glm::inverse(mat)));
    }

    int cubes_id = renderer.add(engine::shape::cube, cubes_shader, model_matrices, normal_matrices);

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

        const glm::mat4 vp = camera.get_perspective(window.get_aspect()) * camera.get_view();

        renderer.set_uniforms(
            cubes_id,
            {
                [&dt](const engine::Shader &sh) { sh.set_float(0, dt); },
                [&vp](const engine::Shader &sh) { sh.set_mat4(1, vp); },
                [](const engine::Shader &sh) { sh.set_vec3(10, glm::vec3(0)); },
                [](const engine::Shader &sh) { sh.set_vec3(11, glm::vec3(1)); },
                [](const engine::Shader &sh) { sh.set_vec3(11, glm::vec3(1)); },
            }
        );
        renderer.set_uniforms(
            light_id,
            {
                [&dt](const engine::Shader &sh) { sh.set_float(0, dt); },
                [&vp](const engine::Shader &sh) { sh.set_mat4(1, vp); },
            }
        );
        renderer.draw();

        window.swap_buffers();
    }

    return 0;
}
