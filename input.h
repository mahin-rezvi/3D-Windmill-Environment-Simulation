#pragma once

#include <array>

class Scene;

class InputController {
public:
    InputController();

    void attachScene(Scene* scene);
    void update(float deltaTime);

    void onKeyDown(unsigned char key, int x, int y);
    void onKeyUp(unsigned char key, int x, int y);
    void onSpecialDown(int key, int x, int y);
    void onSpecialUp(int key, int x, int y);

    bool isKeyDown(unsigned char key) const;
    bool isSpecialDown(int key) const;

private:
    std::array<bool, 256> m_keys;
    std::array<bool, 256> m_specialKeys;
    Scene* m_scene;
};
