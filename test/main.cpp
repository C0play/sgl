#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>

#include "camera/Camera.hpp"
#include "renderer/Renderer.hpp"
#include "renderer/mesh/Mesh.hpp"
#include "renderer/shader/Shader.hpp"
#include "window/Window.hpp"

int main()
{
    const int width = 1920;
    const int height = 1080;

    engine::Window window(width, height, "test");
    glEnable(GL_DEPTH_TEST);

    std::vector<glm::vec3> vertices = {
        {-0.5f, -0.5f, -0.5f},
        {0.5f, -0.5f, -0.5f},
        {0.5f, 0.5f, -0.5f},
        {-0.5f, 0.5f, -0.5f},
        {-0.5f, -0.5f, 0.5f},
        {0.5f, -0.5f, 0.5f},
        {0.5f, 0.5f, 0.5f},
        {-0.5f, 0.5f, 0.5f},
    };

    std::vector<unsigned int> indices = {
        0, 1, 2, 2, 3, 0, // back
        4, 5, 6, 6, 7, 4, // front
        0, 4, 7, 7, 3, 0, // left
        1, 5, 6, 6, 2, 1, // right
        3, 2, 6, 6, 7, 3, // top
        0, 1, 5, 5, 4, 0, // bottom
    };

    engine::Mesh cube(vertices, indices);
    engine::Shader shader("test/cube.vert", "test/cube.frag");
    engine::Shader shader_white("test/cube.vert", "test/white.frag");

    engine::Camera::InitialState st = {.pos = glm::vec3(0), .yaw = 0, .pitch = 0};
    engine::Camera camera(st, 60.0, 2.0, 45.0, 0.1, 100.0);

    engine::Renderer renderer;
    renderer
        .add(
            cube,
            shader,
            {
                glm::translate(glm::mat4(1.0f), glm::vec3(0.0f)),
                glm::translate(glm::mat4(1.0f), glm::vec3(3.0f)),
                glm::translate(glm::mat4(1.0f), glm::vec3(-3.0f)),
            }
        )
        .add(
            cube,
            shader_white,
            {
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

        renderer.draw(camera.get_perspective(window.get_aspect()) * camera.get_view(), now);

        window.swap_buffers();
    }

    return 0;
}
