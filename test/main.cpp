#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <iostream>

#include "mesh/Mesh.hpp"
#include "renderer/Renderer.hpp"
#include "shader/Shader.hpp"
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

    glm::mat4 model = glm::mat4(1.0f);

    engine::Renderer renderer;
    renderer.add(cube, shader, model);

    glm::mat4 view =
        glm::lookAt(glm::vec3(2.0f, 2.0f, 3.0f), glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    glm::mat4 proj =
        glm::perspective(glm::radians(45.0f), static_cast<float>(width) / height, 0.1f, 100.0f);
    glm::mat4 vp = proj * view;

    while (!window.should_close())
    {
        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        window.input
            .add_keyboard_cb(GLFW_KEY_SPACE, GLFW_PRESS, []() { std::cout << "Input works!!!\n"; })
            .add_keyboard_cb(GLFW_KEY_ESCAPE, GLFW_PRESS, [&window]() { window.close(); });

        renderer.draw(vp, static_cast<float>(glfwGetTime()));

        window.swap_buffers();
        window.poll_events();
    }

    return 0;
}
