#include "weather.h"

#include <cmath>

namespace {

float twilightStrength(float nightBlend) {
    return 1.0f - utils::smoothStep(0.10f, 0.52f, std::fabs(nightBlend - 0.50f));
}

}  // namespace

WeatherSystem::WeatherSystem()
    : m_targetRainDensity(420),
      m_activeRainCount(0.0f),
      m_rainEnabled(false),
      m_nightTarget(false),
      m_rainBlend(0.0f),
      m_nightBlend(0.0f),
      m_cloudOffset(0.0f),
      m_starTwinkle(0.0f),
      m_windPhase(0.0f) {}

void WeatherSystem::initialize(int maxDrops) {
    m_rainDrops.resize(maxDrops);
    for (RainDrop& drop : m_rainDrops) {
        respawnDrop(drop, utils::Vec3(0.0f, 0.0f, 0.0f), true);
    }
}

void WeatherSystem::update(float deltaTime, const utils::Vec3& cameraPosition) {
    // Ease toward weather targets so day/night and rain transitions feel gradual.
    approach(m_rainBlend, m_rainEnabled ? 1.0f : 0.0f, deltaTime, 1.8f);
    approach(m_nightBlend, m_nightTarget ? 1.0f : 0.0f, deltaTime, 0.7f);
    approach(m_activeRainCount, m_rainEnabled ? static_cast<float>(m_targetRainDensity) : 0.0f, deltaTime, 3.0f);

    m_cloudOffset += deltaTime * (0.78f + 0.55f * m_rainBlend);
    if (m_cloudOffset > 240.0f) {
        m_cloudOffset -= 240.0f;
    }

    m_starTwinkle += deltaTime * (1.25f + 0.35f * m_nightBlend);
    m_windPhase += deltaTime * (0.85f + 0.80f * m_rainBlend);

    const int activeDrops = getActiveRainCount();
    for (int i = 0; i < activeDrops; ++i) {
        RainDrop& drop = m_rainDrops[static_cast<std::size_t>(i)];
        drop.position.x += drop.driftX * deltaTime;
        drop.position.z += drop.driftZ * deltaTime;
        drop.position.y -= drop.speed * deltaTime;

        const bool outsideBounds =
            std::fabs(drop.position.x - cameraPosition.x) > 55.0f ||
            std::fabs(drop.position.z - cameraPosition.z) > 55.0f;

        if (drop.position.y < 0.25f || outsideBounds) {
            // Keep rain centered around the active camera so exploration stays immersive.
            respawnDrop(drop, cameraPosition, true);
        }
    }
}

void WeatherSystem::setNormalMood() {
    m_rainEnabled = false;
    m_nightTarget = false;
}

void WeatherSystem::toggleRain() {
    m_rainEnabled = !m_rainEnabled;
}

void WeatherSystem::setRainEnabled(bool enabled) {
    m_rainEnabled = enabled;
}

void WeatherSystem::setDay() {
    m_nightTarget = false;
}

void WeatherSystem::setNight() {
    m_nightTarget = true;
}

void WeatherSystem::toggleNight() {
    m_nightTarget = !m_nightTarget;
}

void WeatherSystem::increaseRainDensity() {
    m_targetRainDensity = static_cast<int>(utils::clamp(
        static_cast<float>(m_targetRainDensity + 90), 120.0f, static_cast<float>(m_rainDrops.size())
    ));
}

void WeatherSystem::decreaseRainDensity() {
    m_targetRainDensity = static_cast<int>(utils::clamp(
        static_cast<float>(m_targetRainDensity - 90), 80.0f, static_cast<float>(m_rainDrops.size())
    ));
}

bool WeatherSystem::isRainEnabled() const {
    return m_rainEnabled;
}

float WeatherSystem::getRainBlend() const {
    return m_rainBlend;
}

float WeatherSystem::getNightBlend() const {
    return m_nightBlend;
}

float WeatherSystem::getDayBlend() const {
    return 1.0f - m_nightBlend;
}

float WeatherSystem::getCloudOffset() const {
    return m_cloudOffset;
}

float WeatherSystem::getStarTwinkle() const {
    return m_starTwinkle;
}

float WeatherSystem::getTreeSway() const {
    const float windBase = 1.8f + 3.4f * m_rainBlend + 0.4f * m_nightBlend;
    return std::sin(m_windPhase) * windBase;
}

float WeatherSystem::getFogDensity() const {
    return 0.00055f + 0.0044f * m_rainBlend + 0.0012f * m_nightBlend;
}

int WeatherSystem::getRainDensity() const {
    return m_targetRainDensity;
}

int WeatherSystem::getActiveRainCount() const {
    return static_cast<int>(m_activeRainCount + 0.5f);
}

utils::Color WeatherSystem::getSkyTopColor() const {
    const float twilight = twilightStrength(m_nightBlend);
    const utils::Color dayColor(0.36f, 0.66f, 0.94f);
    const utils::Color duskColor(0.82f, 0.49f, 0.46f);
    const utils::Color nightColor(0.02f, 0.04f, 0.11f);
    const utils::Color rainTint(0.34f, 0.40f, 0.48f);
    const utils::Color daylight = utils::lerpColor(dayColor, duskColor, twilight * 0.78f);
    const float nightBlend = utils::smoothStep(0.30f, 0.96f, m_nightBlend);
    const utils::Color dayNight = utils::lerpColor(daylight, nightColor, nightBlend);
    return utils::lerpColor(dayNight, rainTint, m_rainBlend * 0.74f);
}

utils::Color WeatherSystem::getSkyBottomColor() const {
    const float twilight = twilightStrength(m_nightBlend);
    const utils::Color dayColor(0.98f, 0.91f, 0.72f);
    const utils::Color duskColor(1.00f, 0.64f, 0.30f);
    const utils::Color nightColor(0.08f, 0.11f, 0.23f);
    const utils::Color rainTint(0.56f, 0.60f, 0.68f);
    const utils::Color daylight = utils::lerpColor(dayColor, duskColor, twilight * 0.92f);
    const float nightBlend = utils::smoothStep(0.26f, 0.94f, m_nightBlend);
    const utils::Color dayNight = utils::lerpColor(daylight, nightColor, nightBlend);
    return utils::lerpColor(dayNight, rainTint, m_rainBlend * 0.66f);
}

utils::Vec3 WeatherSystem::getSunPosition() const {
    const float angle = utils::degToRad(utils::lerp(62.0f, 298.0f, m_nightBlend));
    return utils::Vec3(
        std::cos(angle) * 74.0f,
        std::sin(angle) * 42.0f + 4.0f,
        -52.0f + std::sin(angle * 0.58f) * 12.0f
    );
}

utils::Vec3 WeatherSystem::getMoonPosition() const {
    const float sunAngle = utils::degToRad(utils::lerp(62.0f, 298.0f, m_nightBlend));
    const float angle = sunAngle + utils::kPi;
    return utils::Vec3(
        std::cos(angle) * 68.0f,
        std::sin(angle) * 38.0f + 8.0f,
        -54.0f + std::cos(angle * 0.52f) * 10.0f
    );
}

const std::vector<RainDrop>& WeatherSystem::getRainDrops() const {
    return m_rainDrops;
}

void WeatherSystem::respawnDrop(RainDrop& drop, const utils::Vec3& center, bool highSpawn) const {
    drop.position.x = center.x + utils::randomFloat(-50.0f, 50.0f);
    drop.position.z = center.z + utils::randomFloat(-50.0f, 50.0f);
    drop.position.y = highSpawn ? utils::randomFloat(18.0f, 46.0f) : utils::randomFloat(8.0f, 20.0f);
    drop.speed = utils::randomFloat(21.0f, 34.0f);
    drop.length = utils::randomFloat(0.5f, 1.2f);
    drop.driftX = utils::randomFloat(-4.6f, -1.6f);
    drop.driftZ = utils::randomFloat(-0.4f, 0.4f);
}

void WeatherSystem::approach(float& value, float target, float deltaTime, float response) const {
    const float factor = utils::clamp(deltaTime * response, 0.0f, 1.0f);
    value += (target - value) * factor;
}
