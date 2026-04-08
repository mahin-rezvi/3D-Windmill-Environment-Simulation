#pragma once

#include <vector>

#include "camera.h"
#include "lighting.h"
#include "objects.h"
#include "weather.h"

class InputController;

class Scene {
public:
    Scene();

    void initialize();
    void resize(int width, int height);
    void update(float deltaTime);
    void render() const;

    void handleActionKey(unsigned char key);
    void handleSpecialAction(int key);
    void handleContinuousInput(const InputController& input, float deltaTime);

    void printControls() const;

private:
    void buildEnvironment();
    void renderSky() const;
    void renderClouds() const;
    void renderShadows() const;
    void renderOpaqueGeometry() const;
    void renderRain() const;
    void renderOverlay() const;
    void drawShadowCasters() const;

    Camera m_camera;
    WeatherSystem m_weather;
    LightingSystem m_lighting;

    std::vector<objects::TreeInstance> m_trees;
    std::vector<objects::HouseInstance> m_houses;
    std::vector<objects::CloudInstance> m_clouds;
    std::vector<objects::StarInstance> m_stars;
    std::vector<objects::StoneInstance> m_stones;
    std::vector<objects::FlowerInstance> m_flowers;
    std::vector<utils::Vec3> m_grassPatches;

    int m_width;
    int m_height;
    float m_bladeAngle;
    float m_bladeSpeed;
    float m_globalTime;
    bool m_showHelp;
};
