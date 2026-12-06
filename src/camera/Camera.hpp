#pragma once

#include <glm/glm.hpp>

namespace engine
{

enum class Projection
{
    Perspective,
    Orthographic,
};

struct CameraConfig {
    glm::vec3 position = {0.0f, 0.0f, 0.0f};
    float yaw = 0.0f;   // radians
    float pitch = 0.0f; // radians
    float fov = 60.0f;  // degrees
    float near_plane = 0.1f;
    float far_plane = 100.0f;
    float ortho_size = 5.0f;
    float pitch_limit = glm::radians(89.0f);
    Projection projection = Projection::Perspective;
};

class Camera
{
  public:
    explicit Camera(const CameraConfig &config = {});

    glm::mat4 get_view() const;
    glm::mat4 get_projection(float aspect) const;

    const glm::vec3 &get_position() const;
    glm::vec3 get_forward() const;
    glm::vec3 get_right() const;
    glm::vec3 get_up() const;

    void set_position(const glm::vec3 &pos);
    void set_rotation(float yaw, float pitch);
    void look_at(const glm::vec3 &target);

    void move(const glm::vec3 &delta);
    void rotate(float d_yaw, float d_pitch);

    CameraConfig &get_config();
    const CameraConfig &get_config() const;

  private:
    CameraConfig config;
};

} // namespace engine
