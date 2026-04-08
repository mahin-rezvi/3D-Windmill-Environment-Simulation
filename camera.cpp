#include "camera.h"

#include <cmath>

Camera::Camera()
    : m_presets{
          Preset{utils::Vec3(0.0f, 5.8f, 18.5f), 0.0f, -10.0f},
          Preset{utils::Vec3(21.0f, 8.8f, 15.0f), -56.0f, -14.0f},
          Preset{utils::Vec3(-24.0f, 10.0f, 6.0f), 76.0f, -12.0f},
      },
      m_currentPreset(0),
      m_position(),
      m_yaw(0.0f),
      m_pitch(-10.0f) {
    applyPreset(0);
}

void Camera::reset() {
    applyPreset(0);
}

void Camera::cyclePreset() {
    m_currentPreset = (m_currentPreset + 1) % static_cast<int>(m_presets.size());
    applyPreset(m_currentPreset);
}

void Camera::moveForward(float amount) {
    const float yawRadians = utils::degToRad(m_yaw);
    m_position.x += std::sin(yawRadians) * amount;
    m_position.z -= std::cos(yawRadians) * amount;
    constrain();
}

void Camera::strafe(float amount) {
    const float yawRadians = utils::degToRad(m_yaw + 90.0f);
    m_position.x += std::sin(yawRadians) * amount;
    m_position.z -= std::cos(yawRadians) * amount;
    constrain();
}

void Camera::moveVertical(float amount) {
    m_position.y += amount;
    constrain();
}

void Camera::rotateYaw(float degrees) {
    m_yaw += degrees;
    if (m_yaw > 180.0f) {
        m_yaw -= 360.0f;
    }
    if (m_yaw < -180.0f) {
        m_yaw += 360.0f;
    }
}

void Camera::rotatePitch(float degrees) {
    m_pitch = utils::clamp(m_pitch + degrees, -48.0f, 30.0f);
}

void Camera::applyView() const {
    const utils::Vec3 forward = getForwardVector();
    const utils::Vec3 target = m_position + forward;
    gluLookAt(
        m_position.x, m_position.y, m_position.z,
        target.x, target.y, target.z,
        0.0f, 1.0f, 0.0f
    );
}

const utils::Vec3& Camera::getPosition() const {
    return m_position;
}

utils::Vec3 Camera::getForwardVector() const {
    const float yawRadians = utils::degToRad(m_yaw);
    const float pitchRadians = utils::degToRad(m_pitch);
    return utils::normalize(utils::Vec3(
        std::sin(yawRadians) * std::cos(pitchRadians),
        std::sin(pitchRadians),
        -std::cos(yawRadians) * std::cos(pitchRadians)
    ));
}

void Camera::applyPreset(int index) {
    m_currentPreset = index;
    m_position = m_presets[index].position;
    m_yaw = m_presets[index].yaw;
    m_pitch = m_presets[index].pitch;
}

void Camera::constrain() {
    m_position.x = utils::clamp(m_position.x, -70.0f, 70.0f);
    m_position.y = utils::clamp(m_position.y, 2.0f, 30.0f);
    m_position.z = utils::clamp(m_position.z, -70.0f, 85.0f);
}
