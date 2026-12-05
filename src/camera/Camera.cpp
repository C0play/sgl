#include "Camera.hpp"

#include "GLFW/glfw3.h"
#include <cmath>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace engine
{

Camera::Camera(InitialState state, float fov, float lin_speed, float ang_speed, float n, float f)
    : position(state.pos), fov(fov), yaw(state.yaw), pitch(state.pitch), lin_speed(lin_speed),
      ang_speed(ang_speed), n(n), f(f)
{
}

glm::mat4 Camera::get_model()
{
    glm::mat4 translate = glm::translate(glm::mat4(1.0f), position);

    glm::mat4 rotateX = glm::rotate(glm::mat4(1.0f), pitch, glm::vec3(1, 0, 0));
    glm::mat4 rotateY = glm::rotate(glm::mat4(1.0f), yaw, glm::vec3(0, 1, 0));

    glm::mat4 rotation = rotateY * rotateX;
    glm::mat4 model = translate * rotation;
    return model;
}

glm::mat4 Camera::get_view() { return glm::inverse(get_model()); }

glm::mat4 Camera::get_perspective(float aspect)
{
    return glm::perspective(glm::radians(60.0f), aspect, n, f);
}

glm::mat4 Camera::get_orthogonal(float aspect)
{
    const float ortho_size = 0.6f;
    const float right = ortho_size * aspect;
    const float top = ortho_size;

    return glm::ortho(-right, right, -top, top);
}

glm::vec3 Camera::get_forward()
{
    return glm::vec3(
        -std::sin(yaw) * std::cos(pitch),
        std::sin(pitch),
        -std::cos(yaw) * std::cos(pitch)
    );
}

void Camera::update(const Input &input, float dt)
{
    const float move = lin_speed * dt;
    const float turn = glm::radians(ang_speed) * dt;

    // Rotation with arrow keys.
    if (input.down(GLFW_KEY_LEFT))
        rotate(turn, 0.0f);
    if (input.down(GLFW_KEY_RIGHT))
        rotate(-turn, 0.0f);
    if (input.down(GLFW_KEY_UP))
        rotate(0.0f, turn);
    if (input.down(GLFW_KEY_DOWN))
        rotate(0.0f, -turn);

    // Forward/backward with W/S.
    if (input.down(GLFW_KEY_W))
        move_forward(move);
    if (input.down(GLFW_KEY_S))
        move_forward(-move);

    // Left/right with A/D.
    if (input.down(GLFW_KEY_A))
        move_side(-move);
    if (input.down(GLFW_KEY_D))
        move_side(move);

    // Up/down along world Y with Space/Ctrl.
    if (input.down(GLFW_KEY_SPACE))
        move_vertical(move);
    if (input.down(GLFW_KEY_LEFT_CONTROL) || input.down(GLFW_KEY_RIGHT_CONTROL))
        move_vertical(-move);

    // Mouse
    glm::vec2 mouse_delta = input.mouse_delta();

    rotate(-mouse_delta.x * (ang_speed / 40000.0), -mouse_delta.y * (ang_speed / 40000.0));
}

void Camera::move_forward(float distance)
{
    // Camera forward vector points at -z.
    glm::vec3 forward(-std::sin(yaw) * std::cos(pitch), 0.0f, -std::cos(yaw) * std::cos(pitch));

    position += forward * distance;
}

void Camera::move_side(float distance)
{
    // Camera right vector points at +x.
    glm::vec3 right(std::cos(yaw), 0.0f, -std::sin(yaw));
    position += right * distance;
}

void Camera::move_vertical(float distance) { position.y += distance; }

void Camera::rotate(float dYaw, float dPitch)
{
    const float limit = glm::radians(89.0f);

    yaw += dYaw;
    pitch = glm::clamp(pitch + dPitch, -limit, limit);
}

} // namespace engine
