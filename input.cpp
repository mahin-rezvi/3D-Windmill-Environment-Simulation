#include "input.h"

#include <cstdlib>

#include "scene.h"

InputController::InputController() : m_keys{}, m_specialKeys{}, m_scene(nullptr) {}

void InputController::attachScene(Scene* scene) {
    m_scene = scene;
}

void InputController::update(float deltaTime) {
    if (m_scene != nullptr) {
        m_scene->handleContinuousInput(*this, deltaTime);
    }
}

void InputController::onKeyDown(unsigned char key, int, int) {
    if (key == 27) {
        std::exit(0);
    }

    const bool wasDown = m_keys[key];
    m_keys[key] = true;

    if (!wasDown && m_scene != nullptr) {
        m_scene->handleActionKey(key);
    }
}

void InputController::onKeyUp(unsigned char key, int, int) {
    m_keys[key] = false;
}

void InputController::onSpecialDown(int key, int, int) {
    if (key < 0 || key >= static_cast<int>(m_specialKeys.size())) {
        return;
    }

    const bool wasDown = m_specialKeys[static_cast<std::size_t>(key)];
    m_specialKeys[static_cast<std::size_t>(key)] = true;

    if (!wasDown && m_scene != nullptr) {
        m_scene->handleSpecialAction(key);
    }
}

void InputController::onSpecialUp(int key, int, int) {
    if (key < 0 || key >= static_cast<int>(m_specialKeys.size())) {
        return;
    }

    m_specialKeys[static_cast<std::size_t>(key)] = false;
}

bool InputController::isKeyDown(unsigned char key) const {
    return m_keys[key];
}

bool InputController::isSpecialDown(int key) const {
    if (key < 0 || key >= static_cast<int>(m_specialKeys.size())) {
        return false;
    }
    return m_specialKeys[static_cast<std::size_t>(key)];
}
