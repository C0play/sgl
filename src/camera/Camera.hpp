#pragma once

#include <glm/glm.hpp>

#include "input/Input.hpp"

namespace engine
{

class Camera
{
  public:
    struct InitialState
    {
        const glm::vec3 &pos;
        float yaw;
        float pitch;
    };

    Camera(InitialState state, float fov, float lin_speed, float ang_speed, float n, float f);

    glm::mat4 get_model();
    glm::mat4 get_view();
    glm::mat4 get_perspective(float aspect);
    glm::mat4 get_orthogonal(float aspect);

    glm::vec3 get_forward();

    void update(const Input &input, float dt);

  private:
    glm::vec3 position;
    float yaw;
    float pitch;

    float fov;
    float lin_speed;
    float ang_speed;
    const float n;
    const float f;

    void move_forward(float distance);
    void move_side(float distance);
    void move_vertical(float distance);
    void rotate(float dYaw, float dPitch);
};

} // namespace engine
