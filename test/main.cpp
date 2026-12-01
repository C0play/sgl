#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>

#include "camera/Camera.hpp"
#include "renderer/Renderer.hpp"
#include "renderer/shader/Shader.hpp"
#include "renderer/shapes/Shapes.hpp"
#include "window/Window.hpp"

int main()
{
    const int width = 1920;
    const int height = 1080;

    engine::Window window(width, height, "test");
    glEnable(GL_DEPTH_TEST);

    engine::Shader shader("test/cube.vert", "test/cube.frag");
    engine::Shader shader_white("test/cube.vert", "test/white.frag");

    engine::Camera::InitialState st = {.pos = glm::vec3(0.0f, 0.0f, 20.0f), .yaw = 0, .pitch = 0};
    engine::Camera camera(st, 60.0, 2.0, 45.0, 0.1, 100.0);

    engine::Renderer renderer;
    int light_id = renderer.add(
        engine::shape::cube,
        shader_white,
        glm::translate(glm::mat4(1.0f), glm::vec3(0.0f))
    );

    int cubes_id = renderer.add(
        engine::shape::cube,
        shader,
        {
            glm::translate(glm::mat4(1.0f), glm::vec3(3.0f)),
            glm::translate(glm::mat4(1.0f), glm::vec3(-3.0f)),
            glm::translate(glm::mat4(1.0f), glm::vec3(6.0f)),
            glm::translate(glm::mat4(1.0f), glm::vec3(-6.0f)),
        }
    );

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
                [dt](const engine::Shader &sh) { sh.set_float(0, dt); },
                [vp](const engine::Shader &sh) { sh.set_mat4(1, vp); },
                [](const engine::Shader &sh) { sh.set_vec3(10, glm::vec3(0)); },
                [](const engine::Shader &sh) { sh.set_vec3(11, glm::vec3(1)); },
            }
        );
        renderer.draw();

        window.swap_buffers();
    }

    return 0;
}
