#pragma once

#include <array>

#include "utils.h"

class Camera {
public:
    Camera();

    void reset();
    void cyclePreset();

    void moveForward(float amount);
    void strafe(float amount);
    void moveVertical(float amount);
    void rotateYaw(float degrees);
    void rotatePitch(float degrees);

    void applyView() const;

    const utils::Vec3& getPosition() const;
    utils::Vec3 getForwardVector() const;

private:
    struct Preset {
        utils::Vec3 position;
        float yaw;
        float pitch;
    };

    void applyPreset(int index);
    void constrain();

    std::array<Preset, 3> m_presets;
    int m_currentPreset;
    utils::Vec3 m_position;
    float m_yaw;
    float m_pitch;
};
