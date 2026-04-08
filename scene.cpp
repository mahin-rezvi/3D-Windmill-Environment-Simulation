#include "scene.h"

#include "graphics.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "input.h"

namespace {

using utils::Color;
using utils::Vec3;

void drawSkyHemisphere(const Vec3& center, float radius, const Color& horizon, const Color& zenith) {
    const int rings = 18;
    const int slices = 40;

    glPushMatrix();
    glTranslatef(center.x, center.y, center.z);

    for (int ring = 0; ring < rings; ++ring) {
        const float phi0 = static_cast<float>(ring) / static_cast<float>(rings) * (utils::kPi * 0.5f);
        const float phi1 = static_cast<float>(ring + 1) / static_cast<float>(rings) * (utils::kPi * 0.5f);
        const float y0 = std::sin(phi0);
        const float y1 = std::sin(phi1);
        const float r0 = std::cos(phi0);
        const float r1 = std::cos(phi1);

        glBegin(GL_TRIANGLE_STRIP);
        for (int slice = 0; slice <= slices; ++slice) {
            const float theta = static_cast<float>(slice) / static_cast<float>(slices) * utils::kTwoPi;
            const float cosTheta = std::cos(theta);
            const float sinTheta = std::sin(theta);

            const float blend1 = utils::smoothStep(0.0f, 1.0f, std::pow(y1, 0.72f));
            const Color color1 = utils::lerpColor(horizon, zenith, blend1);
            glColor4f(color1.r, color1.g, color1.b, 1.0f);
            glVertex3f(cosTheta * r1 * radius, y1 * radius, sinTheta * r1 * radius);

            const float blend0 = utils::smoothStep(0.0f, 1.0f, std::pow(y0, 0.72f));
            const Color color0 = utils::lerpColor(horizon, zenith, blend0);
            glColor4f(color0.r, color0.g, color0.b, 1.0f);
            glVertex3f(cosTheta * r0 * radius, y0 * radius, sinTheta * r0 * radius);
        }
        glEnd();
    }

    glPopMatrix();
}

Vec3 pickShadowLight(const WeatherSystem& weather) {
    Vec3 primary = weather.getNightBlend() > 0.55f ? weather.getMoonPosition() : weather.getSunPosition();
    if (primary.y < 4.0f) {
        primary.y = 4.0f;
    }
    return primary;
}

}  // namespace

Scene::Scene()
    : m_camera(),
      m_weather(),
      m_lighting(),
      m_trees(),
      m_houses(),
      m_clouds(),
      m_stars(),
      m_stones(),
      m_flowers(),
      m_grassPatches(),
      m_width(1280),
      m_height(720),
      m_bladeAngle(0.0f),
      m_bladeSpeed(90.0f),
      m_globalTime(0.0f),
      m_showHelp(true) {}

void Scene::initialize() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_BLEND);
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
    glEnable(GL_LINE_SMOOTH);

    m_lighting.initialize();
    m_weather.initialize(1500);
    buildEnvironment();
    printControls();
}

void Scene::resize(int width, int height) {
    m_width = width > 1 ? width : 1;
    m_height = height > 1 ? height : 1;

    glViewport(0, 0, m_width, m_height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, static_cast<double>(m_width) / static_cast<double>(m_height), 0.1, 300.0);
    glMatrixMode(GL_MODELVIEW);
}

void Scene::update(float deltaTime) {
    m_globalTime += deltaTime;
    m_bladeAngle = std::fmod(m_bladeAngle + m_bladeSpeed * deltaTime, 360.0f);
    if (m_bladeAngle < 0.0f) {
        m_bladeAngle += 360.0f;
    }
    m_weather.update(deltaTime, m_camera.getPosition());
}

void Scene::render() const {
    const Color clearColor = m_weather.getSkyBottomColor();
    glClearColor(clearColor.r, clearColor.g, clearColor.b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    m_camera.applyView();

    // Render from broad atmospheric layers down to local transparent effects.
    renderSky();
    m_lighting.apply(m_weather);
    renderShadows();
    renderOpaqueGeometry();
    renderClouds();
    renderRain();
    renderOverlay();

    glutSwapBuffers();
}

void Scene::handleActionKey(unsigned char key) {
    switch (key) {
        case 'R':
        case 'r':
            m_weather.toggleRain();
            break;
        case 'M':
        case 'm':
            m_weather.setNormalMood();
            break;
        case 'N':
        case 'n':
            m_weather.setNight();
            break;
        case 'D':
        case 'T':
        case 't':
            m_weather.setDay();
            break;
        case 'b':
            m_bladeSpeed = utils::clamp(m_bladeSpeed + 12.0f, 24.0f, 280.0f);
            break;
        case 'B':
            m_bladeSpeed = utils::clamp(m_bladeSpeed - 12.0f, 24.0f, 280.0f);
            break;
        case 'c':
        case 'C':
            m_camera.cyclePreset();
            break;
        case ' ':
            m_camera.reset();
            break;
        case 'H':
        case 'h':
            m_showHelp = !m_showHelp;
            break;
        default:
            break;
    }
}

void Scene::handleSpecialAction(int key) {
    switch (key) {
        case GLUT_KEY_UP:
            m_weather.increaseRainDensity();
            break;
        case GLUT_KEY_DOWN:
            m_weather.decreaseRainDensity();
            break;
        default:
            break;
    }
}

void Scene::handleContinuousInput(const InputController& input, float deltaTime) {
    const float moveSpeed = 10.5f * deltaTime;
    const float strafeSpeed = 9.4f * deltaTime;
    const float riseSpeed = 7.2f * deltaTime;
    const float turnSpeed = 74.0f * deltaTime;
    const float pitchSpeed = 46.0f * deltaTime;

    if (input.isKeyDown('w') || input.isKeyDown('W')) {
        m_camera.moveForward(moveSpeed);
    }
    if (input.isKeyDown('s') || input.isKeyDown('S')) {
        m_camera.moveForward(-moveSpeed);
    }
    if (input.isKeyDown('a') || input.isKeyDown('A')) {
        m_camera.strafe(-strafeSpeed);
    }
    if (input.isKeyDown('d')) {
        m_camera.strafe(strafeSpeed);
    }
    if (input.isKeyDown('q') || input.isKeyDown('Q')) {
        m_camera.rotateYaw(-turnSpeed);
    }
    if (input.isKeyDown('e') || input.isKeyDown('E')) {
        m_camera.rotateYaw(turnSpeed);
    }
    if (input.isKeyDown('z') || input.isKeyDown('Z')) {
        m_camera.moveVertical(-riseSpeed);
    }
    if (input.isKeyDown('x') || input.isKeyDown('X')) {
        m_camera.moveVertical(riseSpeed);
    }
    if (input.isKeyDown('i') || input.isKeyDown('I')) {
        m_camera.rotatePitch(pitchSpeed);
    }
    if (input.isKeyDown('k') || input.isKeyDown('K')) {
        m_camera.rotatePitch(-pitchSpeed);
    }
    if (input.isSpecialDown(GLUT_KEY_LEFT)) {
        m_camera.rotateYaw(-turnSpeed * 0.75f);
    }
    if (input.isSpecialDown(GLUT_KEY_RIGHT)) {
        m_camera.rotateYaw(turnSpeed * 0.75f);
    }
}

void Scene::printControls() const {
    std::cout << "\n3D Windmill Environment Simulation\n";
    std::cout << "----------------------------------\n";
    std::cout << "Movement: w/s forward-back, a/d strafe, q/e or Left/Right turn, z/x vertical, i/k look up/down\n";
    std::cout << "Weather : r toggle rain, Up/Down change rain density, m reset to normal clear day\n";
    std::cout << "Lighting: n night, t or D day\n";
    std::cout << "Windmill: b faster blades, B slower blades\n";
    std::cout << "Camera  : c cycle preset, Space reset camera, h hide/show overlay, Esc quit\n\n";
}

void Scene::buildEnvironment() {
    m_trees.clear();
    m_houses.clear();
    m_clouds.clear();
    m_stars.clear();
    m_stones.clear();
    m_flowers.clear();
    m_grassPatches.clear();

    m_trees = {
        {Vec3(-8.8f, 0.0f, 10.0f), 1.95f, 1.24f, -1.5f, 1, 0.02f, 0.4f},
        {Vec3(11.8f, 0.0f, 8.0f), 2.35f, 1.34f, 1.0f, 0, 0.04f, 1.0f},
        {Vec3(-10.4f, 0.0f, -9.6f), 1.82f, 1.16f, -2.2f, 0, 0.03f, 1.7f},
        {Vec3(13.4f, 0.0f, -10.5f), 1.70f, 1.06f, 1.8f, 1, 0.00f, 2.3f},
        {Vec3(-17.0f, 0.0f, 12.8f), 1.72f, 1.12f, -1.4f, 0, 0.03f, 0.8f},
        {Vec3(19.6f, 0.0f, 13.0f), 1.66f, 1.00f, 1.1f, 1, 0.00f, 1.3f},
        {Vec3(-18.6f, 0.0f, -15.8f), 1.54f, 1.00f, -1.8f, 1, 0.00f, 2.0f},
        {Vec3(18.5f, 0.0f, -16.8f), 1.60f, 1.02f, 1.6f, 0, 0.05f, 2.6f},
        {Vec3(-28.0f, 0.0f, 18.5f), 1.58f, 1.08f, -1.6f, 0, 0.02f, 3.0f},
        {Vec3(30.8f, 0.0f, 17.5f), 1.64f, 1.06f, 1.5f, 0, 0.05f, 3.6f},
        {Vec3(-27.0f, 0.0f, -15.0f), 1.45f, 0.98f, -1.0f, 1, 0.00f, 4.3f},
        {Vec3(29.2f, 0.0f, -14.6f), 1.58f, 1.02f, 1.2f, 0, 0.03f, 4.9f},
        {Vec3(-36.0f, 0.0f, 6.5f), 1.42f, 0.98f, -1.8f, 1, 0.00f, 5.4f},
        {Vec3(37.5f, 0.0f, 7.0f), 1.66f, 1.05f, 1.2f, 0, 0.03f, 6.1f},
        {Vec3(-42.2f, 0.0f, -8.2f), 1.48f, 0.96f, -1.4f, 0, 0.03f, 3.3f},
        {Vec3(43.5f, 0.0f, -8.0f), 1.52f, 0.96f, 1.3f, 1, 0.00f, 3.9f},
        {Vec3(-45.6f, 0.0f, 14.0f), 1.34f, 0.92f, -1.1f, 1, 0.00f, 4.6f},
        {Vec3(45.0f, 0.0f, 13.6f), 1.38f, 0.94f, 1.1f, 0, 0.03f, 5.2f},
        {Vec3(-16.0f, 0.0f, 30.5f), 1.38f, 0.94f, -1.2f, 1, 0.00f, 6.8f},
        {Vec3(15.2f, 0.0f, 31.8f), 1.44f, 0.98f, 1.0f, 1, 0.00f, 7.4f},
        {Vec3(-40.5f, 0.0f, 34.4f), 1.28f, 0.88f, -1.0f, 1, 0.00f, 5.8f},
        {Vec3(-23.8f, 0.0f, 38.2f), 1.22f, 0.86f, -0.8f, 1, 0.00f, 6.4f},
        {Vec3(24.6f, 0.0f, 39.2f), 1.24f, 0.86f, 0.8f, 1, 0.00f, 7.8f},
        {Vec3(41.8f, 0.0f, 35.6f), 1.30f, 0.90f, 1.0f, 0, 0.04f, 8.2f},
        {Vec3(-39.0f, 0.0f, 22.5f), 1.58f, 1.06f, -1.0f, 0, 0.04f, 8.0f},
        {Vec3(38.0f, 0.0f, 23.0f), 1.60f, 1.04f, 1.0f, 0, 0.05f, 8.6f},
        {Vec3(-44.2f, 0.0f, -30.4f), 1.26f, 0.86f, -1.2f, 1, 0.00f, 8.8f},
        {Vec3(-24.0f, 0.0f, -34.2f), 1.30f, 0.90f, -0.8f, 0, 0.03f, 9.4f},
        {Vec3(24.8f, 0.0f, -35.4f), 1.32f, 0.90f, 0.8f, 1, 0.00f, 10.0f},
        {Vec3(44.5f, 0.0f, -30.6f), 1.28f, 0.88f, 1.1f, 0, 0.03f, 10.6f},
        {Vec3(-10.6f, 0.0f, 47.8f), 1.14f, 0.82f, -0.6f, 1, 0.00f, 11.2f},
        {Vec3(12.8f, 0.0f, 48.6f), 1.16f, 0.82f, 0.6f, 1, 0.00f, 11.8f}
    };

    m_houses = {
        {Vec3(-29.0f, 0.0f, -16.0f), 20.0f, 0.98f, Color(0.97f, 0.95f, 0.90f), Color(0.62f, 0.24f, 0.16f), true},
        {Vec3(30.0f, 0.0f, -14.5f), -18.0f, 0.96f, Color(0.93f, 0.95f, 0.94f), Color(0.54f, 0.24f, 0.16f), true},
        {Vec3(-31.5f, 0.0f, 18.5f), 30.0f, 0.92f, Color(0.99f, 0.96f, 0.90f), Color(0.66f, 0.26f, 0.18f), false},
        {Vec3(32.0f, 0.0f, 17.2f), -30.0f, 0.94f, Color(0.95f, 0.96f, 0.92f), Color(0.60f, 0.30f, 0.18f), true}
    };

    m_clouds = {
        {Vec3(-82.0f, 38.0f, -34.0f), 1.8f, 0.72f},
        {Vec3(-42.0f, 44.0f, -28.0f), 1.7f, 0.78f},
        {Vec3(-6.0f, 47.0f, -34.0f), 2.0f, 0.96f},
        {Vec3(36.0f, 43.0f, -30.0f), 1.8f, 0.84f},
        {Vec3(78.0f, 39.0f, -28.0f), 1.9f, 0.70f},
        {Vec3(-16.0f, 35.0f, -12.0f), 1.35f, 0.62f}
    };

    for (int i = 0; i < 110; ++i) {
        const float azimuth = utils::randomFloat(0.0f, utils::kTwoPi);
        const float elevation = utils::randomFloat(0.18f, 1.10f);
        const float radius = utils::randomFloat(92.0f, 120.0f);
        objects::StarInstance star{};
        star.position = Vec3(
            std::cos(azimuth) * std::cos(elevation) * radius,
            std::sin(elevation) * radius + 6.0f,
            std::sin(azimuth) * std::cos(elevation) * radius - 18.0f
        );
        star.size = utils::randomFloat(1.6f, 2.8f);
        star.phase = utils::randomFloat(0.0f, utils::kTwoPi);
        m_stars.push_back(star);
    }

    const std::vector<Vec3> stonePositions = {
        Vec3(-14.0f, 0.0f, 13.0f), Vec3(14.0f, 0.0f, 13.0f), Vec3(-14.5f, 0.0f, -12.0f), Vec3(14.0f, 0.0f, -12.0f),
        Vec3(-22.0f, 0.0f, 11.0f), Vec3(22.0f, 0.0f, 10.5f), Vec3(-24.0f, 0.0f, -9.0f), Vec3(24.5f, 0.0f, -8.5f),
        Vec3(-33.0f, 0.0f, 5.0f), Vec3(34.0f, 0.0f, 6.0f)
    };
    for (std::size_t i = 0; i < stonePositions.size(); ++i) {
        m_stones.push_back({stonePositions[i], 0.55f + static_cast<float>(i % 4) * 0.16f});
    }

    const std::vector<Vec3> flowerPositions = {
        Vec3(-5.0f, 0.0f, 15.0f), Vec3(5.0f, 0.0f, 15.0f), Vec3(-8.5f, 0.0f, 13.6f), Vec3(8.5f, 0.0f, 13.6f),
        Vec3(-12.0f, 0.0f, 10.0f), Vec3(12.0f, 0.0f, 10.2f), Vec3(-16.0f, 0.0f, 4.5f), Vec3(16.0f, 0.0f, 4.7f),
        Vec3(-23.0f, 0.0f, 11.8f), Vec3(22.0f, 0.0f, 11.6f), Vec3(-20.0f, 0.0f, -8.0f), Vec3(19.0f, 0.0f, -7.8f)
    };
    const std::vector<Color> petalColors = {
        Color(0.97f, 0.56f, 0.62f), Color(0.99f, 0.82f, 0.26f), Color(0.86f, 0.72f, 0.98f), Color(0.98f, 0.97f, 0.98f)
    };
    for (std::size_t i = 0; i < flowerPositions.size(); ++i) {
        m_flowers.push_back({flowerPositions[i], 0.85f + static_cast<float>(i % 3) * 0.18f, petalColors[i % petalColors.size()]});
    }

    for (int i = 0; i < 168; ++i) {
        const float x = utils::randomFloat(-52.0f, 52.0f);
        const float z = utils::randomFloat(-42.0f, 50.0f);
        const bool onDisplayBase = std::fabs(x) < 16.0f && std::fabs(z) < 14.0f;
        const bool nearRoad = (std::fabs(x) < 5.0f && z > 7.0f) ||
                              (x < -10.0f && z > 7.0f && z < 24.0f && std::fabs(z - (0.23f * (-x - 10.0f) + 10.0f)) < 2.0f) ||
                              (x > 10.0f && z > 7.0f && z < 24.0f && std::fabs(z - (0.18f * (x - 10.0f) + 10.0f)) < 2.0f);
        const bool insideFence = std::fabs(x) < 11.5f && std::fabs(z) < 9.0f;
        if (!nearRoad && !insideFence && !onDisplayBase) {
            m_grassPatches.emplace_back(x, 0.0f, z);
        }
    }
}

void Scene::renderSky() const {
    glDisable(GL_LIGHTING);
    glDisable(GL_FOG);
    glDisable(GL_DEPTH_TEST);
    glDepthMask(GL_FALSE);
    glDisable(GL_CULL_FACE);

    const Vec3 cameraPosition = m_camera.getPosition();
    const Color horizon = m_weather.getSkyBottomColor();
    const Color zenith = m_weather.getSkyTopColor();
    drawSkyHemisphere(Vec3(cameraPosition.x, cameraPosition.y - 8.0f, cameraPosition.z), 150.0f, horizon, zenith);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    objects::drawSunAndMoon(
        m_weather.getDayBlend(),
        m_weather.getNightBlend(),
        m_weather.getSunPosition(),
        m_weather.getMoonPosition()
    );
    objects::drawStars(m_stars, m_weather.getStarTwinkle(), m_weather.getNightBlend());
    glDisable(GL_BLEND);

    glEnable(GL_CULL_FACE);
    glDepthMask(GL_TRUE);
    glEnable(GL_DEPTH_TEST);
}

void Scene::renderClouds() const {
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    for (const objects::CloudInstance& cloud : m_clouds) {
        objects::drawCloud(cloud, m_weather.getCloudOffset(), m_weather.getRainBlend(), m_weather.getNightBlend());
    }

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

void Scene::renderShadows() const {
    const Vec3 keyLight = pickShadowLight(m_weather);
    const float groundPlane[4] = {0.0f, 1.0f, 0.0f, -0.03f};
    const float jitterOffsets[2][2] = {
        {0.0f, 0.0f},
        {1.4f, -1.1f}
    };

    glDisable(GL_LIGHTING);
    glDisable(GL_FOG);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    for (int pass = 0; pass < 2; ++pass) {
        const float lightPosition[4] = {
            keyLight.x + jitterOffsets[pass][0],
            keyLight.y,
            keyLight.z + jitterOffsets[pass][1],
            1.0f
        };
        float shadowMatrix[16];
        utils::calculateShadowMatrix(shadowMatrix, groundPlane, lightPosition);

        // Two slightly offset projected passes create a softer-looking ground shadow.
        const float baseShadow = 0.18f - 0.05f * m_weather.getRainBlend() - 0.04f * m_weather.getNightBlend();
        glColor4f(0.0f, 0.0f, 0.0f, pass == 0 ? baseShadow : baseShadow * 0.48f);
        glPushMatrix();
        glMultMatrixf(shadowMatrix);
        drawShadowCasters();
        glPopMatrix();
    }

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
    glEnable(GL_FOG);
}

void Scene::renderOpaqueGeometry() const {
    objects::drawTerrain(90, 80, m_weather.getNightBlend(), m_weather.getRainBlend());
    objects::drawHills(m_weather.getNightBlend(), m_weather.getRainBlend());
    objects::drawRoadNetwork();
    objects::drawFoundationBase(m_weather.getNightBlend(), m_weather.getRainBlend());
    objects::drawFenceLoop(22.0f, 18.0f);
    objects::drawUtilityPoles(m_weather.getNightBlend());

    for (const objects::HouseInstance& house : m_houses) {
        objects::drawHouse(house, m_weather.getNightBlend());
    }

    objects::drawWindmill(m_bladeAngle, m_weather.getTreeSway(), m_weather.getNightBlend());

    for (const objects::TreeInstance& tree : m_trees) {
        objects::drawTree(tree, m_weather.getTreeSway(), m_weather.getNightBlend());
    }

    for (const objects::StoneInstance& stone : m_stones) {
        objects::drawStone(stone);
    }

    for (const utils::Vec3& tuft : m_grassPatches) {
        objects::drawGrassTuft(tuft, 0.9f, m_weather.getTreeSway());
    }

    for (const objects::FlowerInstance& flower : m_flowers) {
        objects::drawFlowerPatch(flower, m_weather.getNightBlend());
    }
}

void Scene::renderRain() const {
    const int activeDrops = m_weather.getActiveRainCount();
    if (activeDrops <= 0) {
        return;
    }

    const std::vector<RainDrop>& drops = m_weather.getRainDrops();

    glDisable(GL_LIGHTING);
    glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glLineWidth(1.3f);

    glBegin(GL_LINES);
    for (int i = 0; i < activeDrops; ++i) {
        const RainDrop& drop = drops[static_cast<std::size_t>(i)];
        const float alpha = 0.20f + 0.26f * m_weather.getRainBlend();
        glColor4f(0.70f, 0.78f, 0.88f, alpha);
        glVertex3f(drop.position.x, drop.position.y, drop.position.z);
        glVertex3f(
            drop.position.x - drop.driftX * 0.05f,
            drop.position.y - drop.length,
            drop.position.z - drop.driftZ * 0.05f
        );
    }
    glEnd();

    glEnable(GL_CULL_FACE);
    glDisable(GL_BLEND);
    glLineWidth(1.0f);
}

void Scene::renderOverlay() const {
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0.0, static_cast<double>(m_width), 0.0, static_cast<double>(m_height));

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_LIGHTING);
    glDisable(GL_FOG);
    glDisable(GL_DEPTH_TEST);

    std::ostringstream status;
    status << "Mood: " << (m_weather.isRainEnabled() ? "Rain" : "Clear")
           << " | Time: " << (m_weather.getNightBlend() > 0.5f ? "Night" : "Day")
           << " | Rain Density: " << m_weather.getRainDensity()
           << " | Blade Speed: " << std::fixed << std::setprecision(0) << m_bladeSpeed;

    glColor4f(0.97f, 0.97f, 0.97f, 1.0f);
    utils::drawText2D(18.0f, static_cast<float>(m_height - 24), "3D Windmill Environment Simulation");
    utils::drawText2D(18.0f, static_cast<float>(m_height - 42), status.str());

    if (m_showHelp) {
        const std::vector<std::string> lines = {
            "w/s move forward/back | a/d strafe | q/e or Left/Right rotate | z/x move down/up | i/k pitch",
            "r toggle rain | Up/Down change rain density | n night | t or D day | m clear normal mood",
            "b faster blades | B slower blades | c cycle camera preset | Space reset camera | h hide help | Esc quit"
        };

        float y = static_cast<float>(m_height - 68);
        for (const std::string& line : lines) {
            utils::drawText2D(18.0f, y, line, GLUT_BITMAP_9_BY_15);
            y -= 20.0f;
        }
    } else {
        utils::drawText2D(18.0f, static_cast<float>(m_height - 68), "Press h to show controls.");
    }

    glEnable(GL_DEPTH_TEST);
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

void Scene::drawShadowCasters() const {
    objects::drawWindmillShadowCaster(m_bladeAngle);
    for (const objects::HouseInstance& house : m_houses) {
        objects::drawHouseShadowCaster(house);
    }
    for (const objects::TreeInstance& tree : m_trees) {
        objects::drawTreeShadowCaster(tree, m_weather.getTreeSway());
    }
}
