#include "Camera.hpp"

#include <cmath>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace engine
{

Camera::Camera(const CameraConfig &config) : config(config)
{
    this->config.pitch = glm::clamp(config.pitch, -config.pitch_limit, config.pitch_limit);
}

glm::mat4 Camera::get_view() const
{
    glm::mat4 rotate_x = glm::rotate(glm::mat4(1.0f), -config.pitch, glm::vec3(1, 0, 0));
    glm::mat4 rotate_y = glm::rotate(glm::mat4(1.0f), -config.yaw, glm::vec3(0, 1, 0));
    glm::mat4 translate = glm::translate(glm::mat4(1.0f), -config.position);

    return rotate_x * rotate_y * translate;
}

glm::mat4 Camera::get_projection(float aspect) const
{
    if (config.projection == Projection::Orthographic)
    {
        const float right = config.ortho_size * aspect;
        const float top = config.ortho_size;
        return glm::ortho(-right, right, -top, top, config.near_plane, config.far_plane);
    }

    return glm::perspective(glm::radians(config.fov), aspect, config.near_plane, config.far_plane);
}

const glm::vec3 &Camera::get_position() const { return config.position; }

glm::vec3 Camera::get_forward() const
{
    return glm::vec3(
        -std::sin(config.yaw) * std::cos(config.pitch),
        std::sin(config.pitch),
        -std::cos(config.yaw) * std::cos(config.pitch)
    );
}

glm::vec3 Camera::get_right() const
{
    return glm::vec3(std::cos(config.yaw), 0.0f, -std::sin(config.yaw));
}

glm::vec3 Camera::get_up() const { return glm::cross(get_right(), get_forward()); }

void Camera::set_position(const glm::vec3 &pos) { config.position = pos; }

void Camera::set_rotation(float yaw, float pitch)
{
    config.yaw = yaw;
    config.pitch = glm::clamp(pitch, -config.pitch_limit, config.pitch_limit);
}

void Camera::look_at(const glm::vec3 &target)
{
    glm::vec3 diff = target - config.position;
    float len = glm::length(diff);
    if (len < 1e-6f)
        return;

    glm::vec3 dir = diff / len;
    set_rotation(std::atan2(-dir.x, -dir.z), std::asin(glm::clamp(dir.y, -1.0f, 1.0f)));
}

void Camera::move(const glm::vec3 &delta) { config.position += delta; }

void Camera::rotate(float d_yaw, float d_pitch)
{
    set_rotation(config.yaw + d_yaw, config.pitch + d_pitch);
}

CameraConfig &Camera::get_config() { return config; }

const CameraConfig &Camera::get_config() const { return config; }

} // namespace engine
