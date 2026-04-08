#pragma once

#include <vector>

#include "utils.h"

struct RainDrop {
    utils::Vec3 position;
    float speed;
    float length;
    float driftX;
    float driftZ;
};

class WeatherSystem {
public:
    WeatherSystem();

    void initialize(int maxDrops);
    void update(float deltaTime, const utils::Vec3& cameraPosition);

    void setNormalMood();
    void toggleRain();
    void setRainEnabled(bool enabled);
    void setDay();
    void setNight();
    void toggleNight();
    void increaseRainDensity();
    void decreaseRainDensity();

    bool isRainEnabled() const;
    float getRainBlend() const;
    float getNightBlend() const;
    float getDayBlend() const;
    float getCloudOffset() const;
    float getStarTwinkle() const;
    float getTreeSway() const;
    float getFogDensity() const;
    int getRainDensity() const;
    int getActiveRainCount() const;

    utils::Color getSkyTopColor() const;
    utils::Color getSkyBottomColor() const;
    utils::Vec3 getSunPosition() const;
    utils::Vec3 getMoonPosition() const;

    const std::vector<RainDrop>& getRainDrops() const;

private:
    void respawnDrop(RainDrop& drop, const utils::Vec3& center, bool highSpawn) const;
    void approach(float& value, float target, float deltaTime, float response) const;

    std::vector<RainDrop> m_rainDrops;
    int m_targetRainDensity;
    float m_activeRainCount;
    bool m_rainEnabled;
    bool m_nightTarget;
    float m_rainBlend;
    float m_nightBlend;
    float m_cloudOffset;
    float m_starTwinkle;
    float m_windPhase;
};
