#include "objects.h"

#include <algorithm>
#include <cmath>
#include <vector>

namespace {

using utils::Color;
using utils::Vec3;

float twilightStrength(float nightBlend) {
    return 1.0f - utils::smoothStep(0.10f, 0.52f, std::fabs(nightBlend - 0.50f));
}

void drawRoadSegment(const Vec3& start, const Vec3& end, float width) {
    const Vec3 direction = utils::normalize(end - start);
    const Vec3 side = utils::normalize(utils::cross(direction, Vec3(0.0f, 1.0f, 0.0f))) * (width * 0.5f);
    const Vec3 startCenter(start.x, objects::terrainHeight(start.x, start.z) + 0.03f, start.z);
    const Vec3 endCenter(end.x, objects::terrainHeight(end.x, end.z) + 0.03f, end.z);
    const float length = std::sqrt((end.x - start.x) * (end.x - start.x) + (end.z - start.z) * (end.z - start.z));
    const float yaw = std::atan2(direction.x, direction.z) * 180.0f / utils::kPi;

    utils::setMaterial(Color(0.46f, 0.45f, 0.42f), Color(0.84f, 0.83f, 0.79f), Color(0.20f, 0.20f, 0.20f), 26.0f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(startCenter.x - side.x, startCenter.y, startCenter.z - side.z);
    glVertex3f(startCenter.x + side.x, startCenter.y, startCenter.z + side.z);
    glVertex3f(endCenter.x + side.x, endCenter.y, endCenter.z + side.z);
    glVertex3f(endCenter.x - side.x, endCenter.y, endCenter.z - side.z);
    glEnd();

    const Vec3 inset = side * 0.58f;
    utils::setMaterial(Color(0.54f, 0.52f, 0.48f), Color(0.90f, 0.89f, 0.85f), Color(0.18f, 0.18f, 0.18f), 20.0f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(startCenter.x - inset.x, startCenter.y + 0.004f, startCenter.z - inset.z);
    glVertex3f(startCenter.x + inset.x, startCenter.y + 0.004f, startCenter.z + inset.z);
    glVertex3f(endCenter.x + inset.x, endCenter.y + 0.004f, endCenter.z + inset.z);
    glVertex3f(endCenter.x - inset.x, endCenter.y + 0.004f, endCenter.z - inset.z);
    glEnd();

    const Vec3 border = side * 1.15f;
    utils::setMaterial(Color(0.34f, 0.26f, 0.18f), Color(0.70f, 0.56f, 0.34f), Color(0.08f, 0.08f, 0.08f), 12.0f);
    glBegin(GL_QUAD_STRIP);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(startCenter.x - border.x, startCenter.y - 0.002f, startCenter.z - border.z);
    glVertex3f(startCenter.x - side.x, startCenter.y, startCenter.z - side.z);
    glVertex3f(endCenter.x - border.x, endCenter.y - 0.002f, endCenter.z - border.z);
    glVertex3f(endCenter.x - side.x, endCenter.y, endCenter.z - side.z);
    glEnd();

    glBegin(GL_QUAD_STRIP);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(startCenter.x + side.x, startCenter.y, startCenter.z + side.z);
    glVertex3f(startCenter.x + border.x, startCenter.y - 0.002f, startCenter.z + border.z);
    glVertex3f(endCenter.x + side.x, endCenter.y, endCenter.z + side.z);
    glVertex3f(endCenter.x + border.x, endCenter.y - 0.002f, endCenter.z + border.z);
    glEnd();

    utils::setMaterial(Color(0.36f, 0.36f, 0.34f), Color(0.70f, 0.70f, 0.68f), Color(0.05f, 0.05f, 0.05f), 4.0f);
    const int seamCount = std::max(2, static_cast<int>(length / 2.8f));
    for (int i = 1; i < seamCount; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(seamCount);
        const Vec3 seamCenter = utils::lerpVec3(startCenter, endCenter, t);
        glPushMatrix();
        glTranslatef(seamCenter.x, seamCenter.y + 0.009f, seamCenter.z);
        glRotatef(yaw, 0.0f, 1.0f, 0.0f);
        utils::drawBox(width * 0.90f, 0.016f, 0.08f);
        glPopMatrix();
    }
}

void drawFenceSpan(const Vec3& start, const Vec3& end, int posts) {
    const Vec3 direction = (end - start) / static_cast<float>(posts);
    const float railLength = std::sqrt(direction.x * direction.x + direction.z * direction.z) * 0.96f;
    const float yaw = std::atan2(direction.x, direction.z) * 180.0f / utils::kPi;

    utils::setMaterial(Color(0.30f, 0.16f, 0.08f), Color(0.74f, 0.42f, 0.18f), Color(0.18f, 0.10f, 0.06f), 18.0f);

    for (int i = 0; i <= posts; ++i) {
        const Vec3 position = start + direction * static_cast<float>(i);
        glPushMatrix();
        glTranslatef(position.x, objects::terrainHeight(position.x, position.z), position.z);
        utils::drawBox(0.16f, 1.35f, 0.16f);
        glPopMatrix();
    }

    for (int i = 0; i < posts; ++i) {
        const Vec3 mid = start + direction * (static_cast<float>(i) + 0.5f);
        const float height = objects::terrainHeight(mid.x, mid.z);
        glPushMatrix();
        glTranslatef(mid.x, height + 0.86f, mid.z);
        glRotatef(yaw, 0.0f, 1.0f, 0.0f);
        utils::drawBox(0.08f, 0.08f, railLength);
        glTranslatef(0.0f, -0.34f, 0.0f);
        utils::drawBox(0.08f, 0.08f, railLength);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(mid.x, height + 0.50f, mid.z);
        glRotatef(yaw, 0.0f, 1.0f, 0.0f);
        glRotatef(38.0f, 0.0f, 0.0f, 1.0f);
        utils::drawBox(0.05f, 0.86f, 0.05f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(mid.x, height + 0.50f, mid.z);
        glRotatef(yaw, 0.0f, 1.0f, 0.0f);
        glRotatef(-38.0f, 0.0f, 0.0f, 1.0f);
        utils::drawBox(0.05f, 0.86f, 0.05f);
        glPopMatrix();
    }
}

void drawWindow() {
    utils::setMaterial(Color(0.26f, 0.08f, 0.06f), Color(0.92f, 0.22f, 0.16f), Color(0.30f, 0.08f, 0.08f), 34.0f);
    glutSolidTorus(0.055f, 0.33f, 14, 28);

    utils::setMaterial(Color(0.12f, 0.12f, 0.14f), Color(0.82f, 0.84f, 0.87f), Color(0.92f, 0.92f, 0.94f), 108.0f);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -0.03f);
    glutSolidSphere(0.23f, 16, 12);
    glPopMatrix();

    utils::setMaterial(Color(0.24f, 0.08f, 0.06f), Color(0.78f, 0.20f, 0.12f), Color(0.10f, 0.04f, 0.04f), 10.0f);
    utils::drawBox(0.04f, 0.55f, 0.05f);
    utils::drawBox(0.55f, 0.04f, 0.05f);
}

void drawBlade() {
    utils::setMaterial(Color(0.64f, 0.64f, 0.64f), Color(0.99f, 0.99f, 0.99f), Color(0.98f, 0.98f, 0.98f), 116.0f);

    glPushMatrix();
    glTranslatef(0.0f, 3.05f, 0.0f);
    utils::drawBox(0.18f, 6.35f, 0.08f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.50f, 4.35f, 0.0f);
    utils::drawBox(0.05f, 5.60f, 0.06f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-0.50f, 4.35f, 0.0f);
    utils::drawBox(0.05f, 5.60f, 0.06f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 6.18f, 0.0f);
    for (int i = 0; i < 8; ++i) {
        utils::drawBox(1.08f, 0.08f, 0.05f);
        glTranslatef(0.0f, -0.66f, 0.0f);
    }
    glPopMatrix();

    glDisable(GL_LIGHTING);
    glColor4f(0.98f, 0.98f, 0.98f, 1.0f);
    glPushMatrix();
    glTranslatef(0.0f, 4.35f, 0.04f);
    glBegin(GL_LINES);
    for (int i = 0; i < 7; ++i) {
        const float y0 = 0.96f + static_cast<float>(i) * 0.66f;
        glVertex3f(-0.52f, y0 - 0.40f, 0.0f);
        glVertex3f(0.52f, y0 + 0.08f, 0.0f);
        glVertex3f(0.52f, y0 - 0.40f, 0.0f);
        glVertex3f(-0.52f, y0 + 0.08f, 0.0f);
    }
    glEnd();
    glPopMatrix();
    glEnable(GL_LIGHTING);
}

void drawBroadleafCanopy(float crownScale) {
    glPushMatrix();
    glScalef(0.96f * crownScale, 0.92f * crownScale, 0.96f * crownScale);
    glutSolidDodecahedron();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.62f, 0.40f, 0.08f);
    glScalef(0.60f * crownScale, 0.58f * crownScale, 0.60f * crownScale);
    glutSolidDodecahedron();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-0.46f, 0.28f, -0.36f);
    glScalef(0.56f * crownScale, 0.54f * crownScale, 0.56f * crownScale);
    glutSolidDodecahedron();
    glPopMatrix();
}

void drawPineCanopy(float crownScale) {
    glPushMatrix();
    glTranslatef(0.0f, 0.02f, 0.0f);
    utils::drawCone(1.08f * crownScale, 2.22f * crownScale, 9);
    glTranslatef(0.0f, 0.90f * crownScale, 0.0f);
    utils::drawCone(0.84f * crownScale, 1.82f * crownScale, 9);
    glTranslatef(0.0f, 0.74f * crownScale, 0.0f);
    utils::drawCone(0.60f * crownScale, 1.42f * crownScale, 9);
    glPopMatrix();
}

void drawHouseBody() {
    utils::drawBox(3.2f, 2.2f, 2.6f);
}

void drawGableRoof() {
    glBegin(GL_TRIANGLES);
    glNormal3f(0.0f, 0.65f, 0.76f);
    glVertex3f(-1.85f, 1.10f, 1.45f);
    glVertex3f(1.85f, 1.10f, 1.45f);
    glVertex3f(0.0f, 2.35f, 1.45f);

    glNormal3f(0.0f, 0.65f, -0.76f);
    glVertex3f(-1.85f, 1.10f, -1.45f);
    glVertex3f(0.0f, 2.35f, -1.45f);
    glVertex3f(1.85f, 1.10f, -1.45f);
    glEnd();

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.72f, 0.69f);
    glVertex3f(-1.85f, 1.10f, 1.45f);
    glVertex3f(0.0f, 2.35f, 1.45f);
    glVertex3f(0.0f, 2.35f, -1.45f);
    glVertex3f(-1.85f, 1.10f, -1.45f);

    glNormal3f(0.0f, 0.72f, -0.69f);
    glVertex3f(1.85f, 1.10f, 1.45f);
    glVertex3f(1.85f, 1.10f, -1.45f);
    glVertex3f(0.0f, 2.35f, -1.45f);
    glVertex3f(0.0f, 2.35f, 1.45f);
    glEnd();
}

void drawWindowPanel() {
    utils::drawBox(0.54f, 0.54f, 0.06f);
    utils::drawBox(0.06f, 0.54f, 0.07f);
    utils::drawBox(0.54f, 0.06f, 0.07f);
}

void drawSaggingWire(const Vec3& start, const Vec3& end, float sag) {
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= 18; ++i) {
        const float t = static_cast<float>(i) / 18.0f;
        Vec3 point = utils::lerpVec3(start, end, t);
        point.y -= std::sin(t * utils::kPi) * sag;
        glVertex3f(point.x, point.y, point.z);
    }
    glEnd();
}

}  // namespace

namespace objects {

float terrainHeight(float x, float z) {
    // Preserve a flatter center around the windmill, then add rolling detail farther out.
    const float distance = std::sqrt(x * x + z * z);
    const float fade = utils::smoothStep(12.0f, 58.0f, distance);
    const float waveA = std::sin(x * 0.055f) * std::cos(z * 0.060f) * 0.48f;
    const float waveB = std::sin((x + z) * 0.035f) * 0.24f;
    return (waveA + waveB) * fade;
}

utils::Vec3 terrainNormal(float x, float z) {
    const float epsilon = 0.3f;
    const float left = terrainHeight(x - epsilon, z);
    const float right = terrainHeight(x + epsilon, z);
    const float down = terrainHeight(x, z - epsilon);
    const float up = terrainHeight(x, z + epsilon);
    return utils::normalize(Vec3(left - right, 2.0f * epsilon, down - up));
}

void drawTerrain(int halfSize, int steps, float nightBlend, float rainBlend) {
    const float twilight = twilightStrength(nightBlend);
    const Color centerLow = utils::lerpColor(Color(0.58f, 0.48f, 0.28f), Color(0.16f, 0.15f, 0.12f), nightBlend);
    const Color centerHigh = utils::lerpColor(Color(0.86f, 0.74f, 0.42f), Color(0.30f, 0.28f, 0.24f), nightBlend);
    const Color meadowLow = utils::lerpColor(Color(0.26f, 0.46f, 0.18f), Color(0.08f, 0.13f, 0.10f), nightBlend);
    const Color meadowHigh = utils::lerpColor(Color(0.60f, 0.80f, 0.34f), Color(0.15f, 0.22f, 0.15f), nightBlend);
    const Color sunsetTint(0.92f, 0.66f, 0.32f);
    const Color rainTint(0.20f, 0.23f, 0.21f);

    const float span = static_cast<float>(halfSize * 2);
    const float step = span / static_cast<float>(steps);

    for (int zIndex = 0; zIndex < steps; ++zIndex) {
        const float z0 = -static_cast<float>(halfSize) + zIndex * step;
        const float z1 = z0 + step;
        glBegin(GL_TRIANGLE_STRIP);
        for (int xIndex = 0; xIndex <= steps; ++xIndex) {
            const float x = -static_cast<float>(halfSize) + xIndex * step;
            const float height0 = terrainHeight(x, z0);
            const float height1 = terrainHeight(x, z1);
            const float radialBlend0 = utils::smoothStep(18.0f, 46.0f, std::sqrt(x * x + z0 * z0));
            const float radialBlend1 = utils::smoothStep(18.0f, 46.0f, std::sqrt(x * x + z1 * z1));
            const Color baseLow0 = utils::lerpColor(centerLow, meadowLow, radialBlend0);
            const Color baseHigh0 = utils::lerpColor(centerHigh, meadowHigh, radialBlend0);
            const Color baseLow1 = utils::lerpColor(centerLow, meadowLow, radialBlend1);
            const Color baseHigh1 = utils::lerpColor(centerHigh, meadowHigh, radialBlend1);

            const float heightBlend0 = utils::smoothStep(-0.8f, 0.8f, height0);
            const float heightBlend1 = utils::smoothStep(-0.8f, 0.8f, height1);
            Color color0 = utils::lerpColor(baseLow0, baseHigh0, heightBlend0);
            Color color1 = utils::lerpColor(baseLow1, baseHigh1, heightBlend1);
            color0 = utils::lerpColor(color0, sunsetTint, twilight * (0.07f + 0.10f * (1.0f - radialBlend0)));
            color1 = utils::lerpColor(color1, sunsetTint, twilight * (0.07f + 0.10f * (1.0f - radialBlend1)));
            color0 = utils::lerpColor(color0, rainTint, rainBlend * 0.40f);
            color1 = utils::lerpColor(color1, rainTint, rainBlend * 0.40f);

            const Vec3 normal0 = terrainNormal(x, z0);
            const Vec3 normal1 = terrainNormal(x, z1);

            utils::setMaterial(color0, color0, Color(0.05f, 0.05f, 0.05f), 6.0f);
            glNormal3f(normal0.x, normal0.y, normal0.z);
            glVertex3f(x, height0, z0);

            utils::setMaterial(color1, color1, Color(0.05f, 0.05f, 0.05f), 6.0f);
            glNormal3f(normal1.x, normal1.y, normal1.z);
            glVertex3f(x, height1, z1);
        }
        glEnd();
    }
}

void drawFoundationBase(float nightBlend, float rainBlend) {
    const float width = 31.0f;
    const float depth = 27.0f;
    const float baseHeight = 0.28f;
    const float topY = 0.16f;
    const float tileInset = 0.06f;
    const int tilesX = 13;
    const int tilesZ = 11;

    const Color sideColor = utils::lerpColor(Color(0.54f, 0.53f, 0.50f), Color(0.20f, 0.21f, 0.24f), nightBlend);
    const Color groutColor = utils::lerpColor(Color(0.66f, 0.66f, 0.64f), Color(0.24f, 0.26f, 0.30f), nightBlend);
    const Color tileLight = utils::lerpColor(Color(0.88f, 0.88f, 0.85f), Color(0.38f, 0.40f, 0.46f), nightBlend);
    const Color tileDark = utils::lerpColor(Color(0.79f, 0.79f, 0.76f), Color(0.30f, 0.32f, 0.38f), nightBlend);
    const Color ringStone = utils::lerpColor(Color(0.70f, 0.66f, 0.56f), Color(0.30f, 0.30f, 0.34f), nightBlend);
    const Color ringCap = utils::lerpColor(Color(0.88f, 0.84f, 0.72f), Color(0.42f, 0.42f, 0.46f), nightBlend);
    const Color rainTint(0.48f, 0.50f, 0.54f);

    const Color sideFinal = utils::lerpColor(sideColor, rainTint, rainBlend * 0.28f);
    const Color groutFinal = utils::lerpColor(groutColor, rainTint, rainBlend * 0.24f);

    utils::setMaterial(sideFinal, sideFinal, Color(0.12f, 0.12f, 0.12f), 24.0f);
    glPushMatrix();
    glTranslatef(0.0f, topY - baseHeight * 0.5f, 0.0f);
    utils::drawBox(width, baseHeight, depth);
    glPopMatrix();

    utils::setMaterial(groutFinal, groutFinal, Color(0.12f, 0.12f, 0.12f), 12.0f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-width * 0.5f, topY, -depth * 0.5f);
    glVertex3f(width * 0.5f, topY, -depth * 0.5f);
    glVertex3f(width * 0.5f, topY, depth * 0.5f);
    glVertex3f(-width * 0.5f, topY, depth * 0.5f);
    glEnd();

    const float tileSpanX = width - 1.0f;
    const float tileSpanZ = depth - 1.0f;
    const float tileWidth = tileSpanX / static_cast<float>(tilesX);
    const float tileDepth = tileSpanZ / static_cast<float>(tilesZ);
    const float startX = -tileSpanX * 0.5f;
    const float startZ = -tileSpanZ * 0.5f;

    for (int zIndex = 0; zIndex < tilesZ; ++zIndex) {
        for (int xIndex = 0; xIndex < tilesX; ++xIndex) {
            const bool alternate = ((xIndex + zIndex) % 2) == 0;
            const float x0 = startX + static_cast<float>(xIndex) * tileWidth + tileInset;
            const float x1 = startX + static_cast<float>(xIndex + 1) * tileWidth - tileInset;
            const float z0 = startZ + static_cast<float>(zIndex) * tileDepth + tileInset;
            const float z1 = startZ + static_cast<float>(zIndex + 1) * tileDepth - tileInset;
            const float accent = utils::smoothStep(0.0f, 8.0f, 8.0f - std::sqrt((x0 + x1) * (x0 + x1) * 0.25f + (z0 + z1) * (z0 + z1) * 0.25f));
            Color tileColor = alternate ? tileLight : tileDark;
            tileColor = utils::lerpColor(tileColor, ringCap, accent * 0.18f);
            tileColor = utils::lerpColor(tileColor, rainTint, rainBlend * 0.22f);

            utils::setMaterial(tileColor, tileColor, Color(0.16f, 0.16f, 0.16f), 28.0f);
            glBegin(GL_QUADS);
            glNormal3f(0.0f, 1.0f, 0.0f);
            glVertex3f(x0, topY + 0.003f, z0);
            glVertex3f(x1, topY + 0.003f, z0);
            glVertex3f(x1, topY + 0.003f, z1);
            glVertex3f(x0, topY + 0.003f, z1);
            glEnd();
        }
    }

    utils::setMaterial(ringStone, ringStone, Color(0.18f, 0.18f, 0.18f), 26.0f);
    glPushMatrix();
    glTranslatef(0.0f, topY + 0.004f, 0.0f);
    utils::drawCylinder(4.5f, 0.24f, 42);
    glPopMatrix();

    utils::setMaterial(ringCap, ringCap, Color(0.20f, 0.20f, 0.20f), 34.0f);
    glPushMatrix();
    glTranslatef(0.0f, topY + 0.24f, 0.0f);
    utils::drawCylinder(3.95f, 0.06f, 42);
    glPopMatrix();

    const Color pathColor = utils::lerpColor(Color(0.85f, 0.83f, 0.78f), Color(0.34f, 0.36f, 0.40f), nightBlend);
    utils::setMaterial(pathColor, pathColor, Color(0.16f, 0.16f, 0.16f), 18.0f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-1.25f, topY + 0.012f, 2.45f);
    glVertex3f(1.25f, topY + 0.012f, 2.45f);
    glVertex3f(1.25f, topY + 0.012f, depth * 0.5f - 1.5f);
    glVertex3f(-1.25f, topY + 0.012f, depth * 0.5f - 1.5f);
    glEnd();
}

void drawRoadNetwork() {
    drawRoadSegment(Vec3(0.0f, 0.0f, 42.0f), Vec3(0.0f, 0.0f, 13.7f), 4.6f);
    drawRoadSegment(Vec3(-1.5f, 0.0f, 11.8f), Vec3(-31.0f, 0.0f, 18.5f), 2.8f);
    drawRoadSegment(Vec3(1.5f, 0.0f, 11.6f), Vec3(32.0f, 0.0f, 17.0f), 2.8f);
    drawRoadSegment(Vec3(-1.2f, 0.0f, 5.6f), Vec3(-29.0f, 0.0f, -16.0f), 2.5f);
    drawRoadSegment(Vec3(1.2f, 0.0f, 5.6f), Vec3(30.0f, 0.0f, -15.0f), 2.5f);
}

void drawFenceLoop(float width, float depth) {
    const float halfWidth = width * 0.5f;
    const float halfDepth = depth * 0.5f;
    const float gateHalfWidth = 2.4f;

    drawFenceSpan(Vec3(-halfWidth, 0.0f, -halfDepth), Vec3(halfWidth, 0.0f, -halfDepth), 20);
    drawFenceSpan(Vec3(-halfWidth, 0.0f, halfDepth), Vec3(-gateHalfWidth, 0.0f, halfDepth), 9);
    drawFenceSpan(Vec3(gateHalfWidth, 0.0f, halfDepth), Vec3(halfWidth, 0.0f, halfDepth), 9);
    drawFenceSpan(Vec3(-halfWidth, 0.0f, -halfDepth), Vec3(-halfWidth, 0.0f, halfDepth), 18);
    drawFenceSpan(Vec3(halfWidth, 0.0f, -halfDepth), Vec3(halfWidth, 0.0f, halfDepth), 18);
}

void drawHills(float nightBlend, float rainBlend) {
    struct HillProfile {
        Vec3 position;
        Vec3 scale;
        float warmth;
    };

    const float twilight = twilightStrength(nightBlend);
    const Color nearHill = utils::lerpColor(Color(0.44f, 0.62f, 0.36f), Color(0.09f, 0.14f, 0.11f), nightBlend);
    const Color farHill = utils::lerpColor(Color(0.60f, 0.74f, 0.58f), Color(0.08f, 0.10f, 0.14f), nightBlend);
    const Color duskHill(0.90f, 0.72f, 0.42f);
    const Color rainyHill(0.20f, 0.22f, 0.24f);

    const std::vector<HillProfile> farLayer = {
        {Vec3(-92.0f, -16.0f, -120.0f), Vec3(42.0f, 14.0f, 18.0f), 0.10f},
        {Vec3(-48.0f, -14.0f, -126.0f), Vec3(38.0f, 12.0f, 17.0f), 0.14f},
        {Vec3(2.0f, -13.0f, -122.0f), Vec3(44.0f, 13.0f, 20.0f), 0.18f},
        {Vec3(56.0f, -14.5f, -124.0f), Vec3(40.0f, 12.5f, 18.0f), 0.14f},
        {Vec3(104.0f, -16.0f, -118.0f), Vec3(38.0f, 13.0f, 18.0f), 0.10f}
    };
    const std::vector<HillProfile> nearLayer = {
        {Vec3(-78.0f, -11.5f, -86.0f), Vec3(32.0f, 10.0f, 15.0f), 0.14f},
        {Vec3(-40.0f, -9.0f, -92.0f), Vec3(30.0f, 11.0f, 16.0f), 0.18f},
        {Vec3(-6.0f, -8.2f, -84.0f), Vec3(34.0f, 11.8f, 15.0f), 0.24f},
        {Vec3(28.0f, -9.2f, -90.0f), Vec3(31.0f, 10.6f, 15.0f), 0.18f},
        {Vec3(66.0f, -10.8f, -84.0f), Vec3(28.0f, 10.0f, 14.0f), 0.14f}
    };

    for (const HillProfile& hill : farLayer) {
        Color color = utils::lerpColor(farHill, duskHill, twilight * hill.warmth);
        color = utils::lerpColor(color, rainyHill, rainBlend * 0.28f);
        utils::setMaterial(color, color, Color(0.04f, 0.04f, 0.04f), 5.0f);

        glPushMatrix();
        glTranslatef(hill.position.x, hill.position.y, hill.position.z);
        glScalef(hill.scale.x, hill.scale.y, hill.scale.z);
        glutSolidSphere(1.0f, 30, 18);
        glPopMatrix();
    }

    for (const HillProfile& hill : nearLayer) {
        Color color = utils::lerpColor(nearHill, duskHill, twilight * hill.warmth);
        color = utils::lerpColor(color, rainyHill, rainBlend * 0.32f);
        utils::setMaterial(color, color, Color(0.04f, 0.04f, 0.04f), 5.0f);

        glPushMatrix();
        glTranslatef(hill.position.x, hill.position.y, hill.position.z);
        glScalef(hill.scale.x, hill.scale.y, hill.scale.z);
        glutSolidSphere(1.0f, 30, 18);
        glPopMatrix();
    }
}

void drawUtilityPoles(float nightBlend) {
    const Color poleColor = utils::lerpColor(Color(0.28f, 0.18f, 0.10f), Color(0.12f, 0.12f, 0.14f), nightBlend);
    const std::vector<Vec3> poles = {
        Vec3(-22.0f, 0.0f, 13.0f),
        Vec3(-38.0f, 0.0f, 8.0f)
    };

    utils::setMaterial(poleColor, poleColor, Color(0.10f, 0.08f, 0.06f), 10.0f);
    for (const Vec3& position : poles) {
        const float baseY = terrainHeight(position.x, position.z);
        glPushMatrix();
        glTranslatef(position.x, baseY + 2.2f, position.z);
        utils::drawCylinder(0.10f, 4.8f, 12);
        glTranslatef(0.0f, 4.0f, 0.0f);
        utils::drawBox(1.7f, 0.08f, 0.10f);
        glPopMatrix();
    }

    glDisable(GL_LIGHTING);
    glLineWidth(2.0f);
    glColor4f(0.12f, 0.10f, 0.10f, 1.0f);
    drawSaggingWire(
        Vec3(poles[0].x, terrainHeight(poles[0].x, poles[0].z) + 6.1f, poles[0].z),
        Vec3(poles[1].x, terrainHeight(poles[1].x, poles[1].z) + 6.0f, poles[1].z),
        0.8f
    );
    glLineWidth(1.0f);
    glEnable(GL_LIGHTING);
}

void drawWindmill(float bladeAngleDegrees, float, float nightBlend) {
    glPushMatrix();
    glTranslatef(0.0f, terrainHeight(0.0f, 0.0f) + 0.46f, 0.0f);

    const float twilight = twilightStrength(nightBlend);
    Color baseStone = utils::lerpColor(Color(0.74f, 0.70f, 0.60f), Color(0.30f, 0.32f, 0.36f), nightBlend);
    Color towerColor = utils::lerpColor(Color(0.99f, 0.98f, 0.94f), Color(0.56f, 0.58f, 0.64f), nightBlend);
    Color towerTrim = utils::lerpColor(Color(0.92f, 0.88f, 0.82f), Color(0.40f, 0.42f, 0.48f), nightBlend);
    Color roofStraw = utils::lerpColor(Color(0.82f, 0.68f, 0.38f), Color(0.38f, 0.34f, 0.28f), nightBlend);
    Color roofBand = utils::lerpColor(Color(0.68f, 0.52f, 0.24f), Color(0.30f, 0.28f, 0.24f), nightBlend);

    baseStone = utils::lerpColor(baseStone, Color(0.82f, 0.66f, 0.44f), twilight * 0.08f);
    towerColor = utils::lerpColor(towerColor, Color(1.00f, 0.92f, 0.80f), twilight * 0.16f);
    towerTrim = utils::lerpColor(towerTrim, Color(0.88f, 0.74f, 0.60f), twilight * 0.10f);
    roofStraw = utils::lerpColor(roofStraw, Color(0.92f, 0.70f, 0.34f), twilight * 0.18f);
    roofBand = utils::lerpColor(roofBand, Color(0.80f, 0.56f, 0.22f), twilight * 0.14f);

    utils::setMaterial(baseStone, baseStone, Color(0.16f, 0.16f, 0.16f), 22.0f);
    glPushMatrix();
    utils::drawCylinder(2.95f, 0.34f, 40);
    glPopMatrix();

    utils::setMaterial(Color(0.32f, 0.32f, 0.30f), towerColor, Color(0.48f, 0.48f, 0.48f), 68.0f);
    glPushMatrix();
    glTranslatef(0.0f, 0.34f, 0.0f);
    utils::drawTaperedCylinder(2.62f, 2.02f, 11.9f, 44);
    glPopMatrix();

    utils::setMaterial(towerTrim, towerTrim, Color(0.18f, 0.18f, 0.18f), 24.0f);
    for (int strip = 0; strip < 8; ++strip) {
        const float angle = static_cast<float>(strip) * 45.0f;
        const float radius = 2.28f;
        const float radians = utils::degToRad(angle);
        glPushMatrix();
        glTranslatef(std::sin(radians) * radius, 6.1f, std::cos(radians) * radius);
        glRotatef(angle, 0.0f, 1.0f, 0.0f);
        utils::drawBox(0.08f, 10.4f, 0.12f);
        glPopMatrix();
    }

    utils::setMaterial(roofBand, roofBand, Color(0.14f, 0.12f, 0.08f), 18.0f);
    glPushMatrix();
    glTranslatef(0.0f, 12.05f, 0.0f);
    utils::drawCylinder(2.78f, 0.22f, 36);
    glPopMatrix();

    utils::setMaterial(Color(0.32f, 0.24f, 0.12f), roofStraw, Color(0.22f, 0.18f, 0.10f), 24.0f);
    glPushMatrix();
    glTranslatef(0.0f, 12.05f, 0.0f);
    utils::drawCone(2.95f, 4.35f, 40);
    glPopMatrix();

    utils::setMaterial(Color(0.30f, 0.24f, 0.12f), roofBand, Color(0.12f, 0.10f, 0.06f), 16.0f);
    for (int band = 0; band < 6; ++band) {
        const float y = 12.22f + static_cast<float>(band) * 0.48f;
        const float radius = 2.70f - static_cast<float>(band) * 0.28f;
        glPushMatrix();
        glTranslatef(0.0f, y, 0.0f);
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        glutSolidTorus(0.035f, radius, 10, 28);
        glPopMatrix();
    }

    utils::setMaterial(Color(0.18f, 0.04f, 0.04f), Color(0.90f, 0.16f, 0.10f), Color(0.34f, 0.08f, 0.06f), 56.0f);
    glPushMatrix();
    glTranslatef(0.0f, 1.65f, 2.48f);
    utils::drawBox(1.08f, 2.62f, 0.16f);
    glTranslatef(0.0f, 1.14f, 0.0f);
    utils::drawBox(1.24f, 0.16f, 0.10f);
    glPopMatrix();

    utils::setMaterial(Color(0.72f, 0.72f, 0.70f), Color(0.96f, 0.96f, 0.94f), Color(0.18f, 0.18f, 0.18f), 18.0f);
    glPushMatrix();
    glTranslatef(0.0f, 0.44f, 2.52f);
    utils::drawBox(1.44f, 0.10f, 0.30f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 0.12f, 2.66f);
    utils::drawBox(1.50f, 0.14f, 0.54f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 6.1f, 2.06f);
    drawWindow();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-1.48f, 7.85f, 1.34f);
    glRotatef(34.0f, 0.0f, 1.0f, 0.0f);
    drawWindow();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(1.48f, 7.65f, 1.34f);
    glRotatef(-34.0f, 0.0f, 1.0f, 0.0f);
    drawWindow();
    glPopMatrix();

    utils::setMaterial(Color(0.30f, 0.22f, 0.14f), Color(0.78f, 0.62f, 0.44f), Color(0.18f, 0.14f, 0.10f), 22.0f);
    glPushMatrix();
    glTranslatef(0.0f, 7.55f, 2.00f);
    glRotatef(-18.0f, 1.0f, 0.0f, 0.0f);
    utils::drawBox(0.18f, 0.24f, 1.18f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 7.65f, 2.20f);
    utils::drawBox(1.42f, 0.20f, 0.18f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 7.75f, 2.46f);
    glRotatef(bladeAngleDegrees, 0.0f, 0.0f, 1.0f);
    glTranslatef(0.0f, 0.0f, 0.34f);

    utils::setMaterial(Color(0.16f, 0.12f, 0.08f), Color(0.60f, 0.48f, 0.34f), Color(0.12f, 0.10f, 0.08f), 24.0f);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -0.24f);
    utils::drawCylinder(0.22f, 0.58f, 22);
    glPopMatrix();

    utils::setMaterial(Color(0.18f, 0.18f, 0.20f), Color(0.34f, 0.34f, 0.36f), Color(0.90f, 0.90f, 0.92f), 88.0f);
    glutSolidSphere(0.36f, 18, 14);
    glPushMatrix();
    utils::drawBox(0.38f, 0.38f, 0.24f);
    glPopMatrix();
    glTranslatef(0.0f, 0.0f, 0.18f);

    for (int blade = 0; blade < 4; ++blade) {
        glPushMatrix();
        glRotatef(static_cast<float>(blade) * 90.0f, 0.0f, 0.0f, 1.0f);
        drawBlade();
        glPopMatrix();
    }
    glPopMatrix();

    utils::setMaterial(Color(0.22f, 0.22f, 0.24f), Color(0.52f, 0.52f, 0.56f), Color(0.18f, 0.18f, 0.18f), 16.0f);
    glPushMatrix();
    glTranslatef(0.0f, 4.2f, 1.98f);
    glRotatef(-10.0f, 1.0f, 0.0f, 0.0f);
    utils::drawBox(0.10f, 7.5f, 0.10f);
    glPopMatrix();

    utils::setMaterial(Color(0.34f, 0.26f, 0.12f), Color(1.00f, 0.84f, 0.38f), Color(0.96f, 0.84f, 0.40f), 52.0f);
    glPushMatrix();
    glTranslatef(0.0f, 3.25f, 2.58f);
    utils::drawSphere(0.16f, 16, 12);
    glPopMatrix();

    glPopMatrix();
}

void drawWindmillShadowCaster(float bladeAngleDegrees) {
    glPushMatrix();
    glTranslatef(0.0f, terrainHeight(0.0f, 0.0f) + 0.46f, 0.0f);

    glPushMatrix();
    utils::drawCylinder(2.95f, 0.34f, 24);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 0.34f, 0.0f);
    utils::drawTaperedCylinder(2.62f, 2.02f, 11.9f, 28);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 12.05f, 0.0f);
    utils::drawCone(2.95f, 4.35f, 24);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 7.75f, 2.46f);
    glRotatef(bladeAngleDegrees, 0.0f, 0.0f, 1.0f);
    glTranslatef(0.0f, 0.0f, 0.34f);
    glutSolidSphere(0.36f, 14, 10);
    for (int blade = 0; blade < 4; ++blade) {
        glPushMatrix();
        glRotatef(static_cast<float>(blade) * 90.0f, 0.0f, 0.0f, 1.0f);
        glTranslatef(0.0f, 3.15f, 0.0f);
        utils::drawBox(0.24f, 6.4f, 0.08f);
        glPopMatrix();
    }
    glPopMatrix();

    glPopMatrix();
}

void drawTree(const TreeInstance& tree, float swayAmount, float nightBlend) {
    glPushMatrix();
    glTranslatef(tree.position.x, terrainHeight(tree.position.x, tree.position.z), tree.position.z);
    glScalef(tree.scale, tree.scale, tree.scale);

    const float twilight = twilightStrength(nightBlend);
    const float crownBase = tree.variant == 0 ? 2.70f : 2.84f;

    utils::setMaterial(Color(0.26f, 0.15f, 0.08f), Color(0.58f, 0.32f, 0.12f), Color(0.10f, 0.06f, 0.04f), 16.0f);
    glPushMatrix();
    glRotatef(tree.trunkLean, 0.0f, 0.0f, 1.0f);
    utils::drawCylinder(0.24f, 2.9f, 18);
    if (tree.variant == 1) {
        glPushMatrix();
        glTranslatef(0.0f, 2.56f, 0.0f);
        utils::drawTaperedCylinder(0.34f, 0.12f, 0.34f, 12);
        glPopMatrix();
    }
    glTranslatef(0.0f, crownBase, 0.0f);
    glRotatef(std::sin(tree.phase + swayAmount * 0.09f) * (3.6f + swayAmount * 0.18f), 0.0f, 0.0f, 1.0f);
    glRotatef(std::cos(tree.phase + swayAmount * 0.07f) * 2.5f, 1.0f, 0.0f, 0.0f);

    Color leafColorA = utils::lerpColor(Color(0.30f + tree.hueShift, 0.68f, 0.24f), Color(0.10f, 0.18f, 0.11f), nightBlend * 0.82f);
    Color leafColorB = utils::lerpColor(Color(0.18f + tree.hueShift * 0.5f, 0.54f, 0.18f), Color(0.08f, 0.14f, 0.10f), nightBlend * 0.82f);
    leafColorA = utils::lerpColor(leafColorA, Color(0.70f, 0.60f, 0.20f), twilight * 0.08f);
    leafColorB = utils::lerpColor(leafColorB, Color(0.58f, 0.50f, 0.16f), twilight * 0.06f);
    const Color canopy = tree.variant == 0 ? leafColorA : leafColorB;
    utils::setMaterial(canopy, canopy, Color(0.12f, 0.16f, 0.12f), 14.0f);

    if (tree.variant == 0) {
        drawBroadleafCanopy(tree.crownScale);
    } else {
        drawPineCanopy(tree.crownScale);
    }
    glPopMatrix();
    glPopMatrix();
}

void drawTreeShadowCaster(const TreeInstance& tree, float swayAmount) {
    const float crownBase = tree.variant == 0 ? 2.70f : 2.84f;

    glPushMatrix();
    glTranslatef(tree.position.x, terrainHeight(tree.position.x, tree.position.z), tree.position.z);
    glScalef(tree.scale, tree.scale, tree.scale);
    glRotatef(tree.trunkLean, 0.0f, 0.0f, 1.0f);
    utils::drawCylinder(0.24f, 2.9f, 12);
    if (tree.variant == 1) {
        glPushMatrix();
        glTranslatef(0.0f, 2.56f, 0.0f);
        utils::drawTaperedCylinder(0.34f, 0.12f, 0.34f, 8);
        glPopMatrix();
    }
    glTranslatef(0.0f, crownBase, 0.0f);
    glRotatef(std::sin(tree.phase + swayAmount * 0.09f) * (3.6f + swayAmount * 0.18f), 0.0f, 0.0f, 1.0f);
    if (tree.variant == 0) {
        glutSolidSphere(1.2f * tree.crownScale, 16, 12);
    } else {
        drawPineCanopy(tree.crownScale);
    }
    glPopMatrix();
}

void drawHouse(const HouseInstance& house, float nightBlend) {
    const float twilight = twilightStrength(nightBlend);
    const Color wallColor = utils::lerpColor(house.wallColor, Color(1.00f, 0.88f, 0.72f), twilight * 0.14f);
    const Color roofColor = utils::lerpColor(house.roofColor, Color(0.82f, 0.38f, 0.20f), twilight * 0.12f);

    glPushMatrix();
    glTranslatef(house.position.x, terrainHeight(house.position.x, house.position.z), house.position.z);
    glRotatef(house.rotation, 0.0f, 1.0f, 0.0f);
    glScalef(house.scale, house.scale, house.scale);

    utils::setMaterial(Color(0.24f, 0.24f, 0.22f), wallColor, Color(0.24f, 0.24f, 0.24f), 24.0f);
    glPushMatrix();
    glTranslatef(0.0f, -0.08f, 0.0f);
    utils::setMaterial(Color(0.28f, 0.26f, 0.24f), Color(0.66f, 0.64f, 0.60f), Color(0.12f, 0.12f, 0.12f), 12.0f);
    utils::drawBox(3.45f, 0.18f, 2.84f);
    glPopMatrix();

    utils::setMaterial(Color(0.24f, 0.24f, 0.22f), wallColor, Color(0.24f, 0.24f, 0.24f), 24.0f);
    drawHouseBody();

    utils::setMaterial(Color(0.20f, 0.18f, 0.16f), roofColor, Color(0.12f, 0.12f, 0.12f), 26.0f);
    drawGableRoof();

    utils::setMaterial(Color(0.22f, 0.10f, 0.06f), Color(0.72f, 0.20f, 0.12f), Color(0.16f, 0.06f, 0.04f), 18.0f);
    glPushMatrix();
    glTranslatef(0.0f, 0.1f, 1.35f);
    utils::drawBox(0.56f, 1.1f, 0.12f);
    glPopMatrix();

    Color glass = utils::lerpColor(Color(0.58f, 0.72f, 0.82f), Color(0.96f, 0.66f, 0.28f), twilight * 0.48f);
    glass = utils::lerpColor(glass, Color(0.96f, 0.80f, 0.26f), nightBlend * 0.78f);
    utils::setMaterial(Color(0.08f, 0.10f, 0.12f), glass, Color(0.42f, 0.42f, 0.46f), 42.0f);
    glPushMatrix();
    glTranslatef(-0.95f, 0.42f, 1.35f);
    drawWindowPanel();
    glTranslatef(1.90f, 0.0f, 0.0f);
    drawWindowPanel();
    glPopMatrix();

    if (house.chimney) {
        utils::setMaterial(Color(0.14f, 0.12f, 0.12f), Color(0.42f, 0.36f, 0.34f), Color(0.08f, 0.08f, 0.08f), 8.0f);
        glPushMatrix();
        glTranslatef(-0.7f, 2.0f, -0.5f);
        utils::drawBox(0.34f, 1.2f, 0.34f);
        glPopMatrix();
    }

    glPopMatrix();
}

void drawHouseShadowCaster(const HouseInstance& house) {
    glPushMatrix();
    glTranslatef(house.position.x, terrainHeight(house.position.x, house.position.z), house.position.z);
    glRotatef(house.rotation, 0.0f, 1.0f, 0.0f);
    glScalef(house.scale, house.scale, house.scale);
    utils::drawBox(3.2f, 2.2f, 2.6f);
    glTranslatef(0.0f, 1.4f, 0.0f);
    utils::drawCone(2.1f, 1.4f, 4);
    glPopMatrix();
}

void drawCloud(const CloudInstance& cloud, float cloudOffset, float rainBlend, float nightBlend) {
    const float wrappedX = std::fmod(cloud.position.x + cloudOffset * cloud.speedMultiplier + 120.0f, 240.0f) - 120.0f;
    const float y = cloud.position.y;
    const float z = cloud.position.z;
    const float twilight = twilightStrength(nightBlend);

    const Color brightCloud = utils::lerpColor(Color(1.00f, 1.00f, 0.99f, 0.84f), Color(0.72f, 0.74f, 0.78f, 0.84f), rainBlend);
    const Color sunsetCloud = utils::lerpColor(brightCloud, Color(0.98f, 0.76f, 0.60f, 0.80f), twilight * 0.44f);
    const Color cloudColor = utils::lerpColor(sunsetCloud, Color(0.26f, 0.30f, 0.38f, 0.72f), nightBlend * 0.75f);
    glColor4f(cloudColor.r, cloudColor.g, cloudColor.b, cloudColor.a);

    glPushMatrix();
    glTranslatef(wrappedX, y, z);
    glScalef(cloud.scale, cloud.scale, cloud.scale);
    glutSolidSphere(2.3f, 18, 12);
    glTranslatef(2.1f, 0.4f, 0.2f);
    glutSolidSphere(1.8f, 18, 12);
    glTranslatef(-4.0f, 0.2f, -0.2f);
    glutSolidSphere(1.7f, 18, 12);
    glTranslatef(1.8f, 0.8f, 1.2f);
    glutSolidSphere(1.6f, 18, 12);
    glPopMatrix();
}

void drawStars(const std::vector<StarInstance>& stars, float twinkleTime, float nightBlend) {
    if (nightBlend < 0.05f) {
        return;
    }

    glPointSize(2.4f);
    glBegin(GL_POINTS);
    for (const StarInstance& star : stars) {
        const float pulse = 0.55f + 0.45f * std::sin(twinkleTime * 2.5f + star.phase);
        glColor4f(0.88f, 0.90f, 1.0f, pulse * nightBlend);
        glVertex3f(star.position.x, star.position.y, star.position.z);
    }
    glEnd();
}

void drawSunAndMoon(float dayBlend, float nightBlend, const Vec3& sunPosition, const Vec3& moonPosition) {
    const float twilight = twilightStrength(nightBlend);
    const Color sunCore = utils::lerpColor(
        Color(1.00f, 0.94f, 0.66f, 0.88f * dayBlend),
        Color(1.00f, 0.70f, 0.32f, 0.94f * dayBlend),
        twilight * 0.92f
    );
    const Color sunHalo = utils::lerpColor(
        Color(1.00f, 0.82f, 0.28f, 0.18f * dayBlend),
        Color(1.00f, 0.46f, 0.16f, 0.28f * dayBlend),
        twilight * 0.92f
    );

    glPushMatrix();
    glTranslatef(sunPosition.x, sunPosition.y, sunPosition.z);
    glColor4f(sunCore.r, sunCore.g, sunCore.b, sunCore.a);
    glutSolidSphere(3.1f, 22, 18);
    glColor4f(sunHalo.r, sunHalo.g, sunHalo.b, sunHalo.a);
    glutSolidSphere(4.8f, 22, 18);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(moonPosition.x, moonPosition.y, moonPosition.z);
    glColor4f(0.90f, 0.94f, 1.0f, 0.82f * nightBlend);
    glutSolidSphere(2.3f, 20, 16);
    glColor4f(0.82f, 0.88f, 1.0f, 0.13f * nightBlend);
    glutSolidSphere(3.6f, 20, 16);
    glPopMatrix();
}

void drawFlowerPatch(const FlowerInstance& flower, float nightBlend) {
    const float baseY = terrainHeight(flower.position.x, flower.position.z);
    glPushMatrix();
    glTranslatef(flower.position.x, baseY, flower.position.z);
    glScalef(flower.scale, flower.scale, flower.scale);

    utils::setMaterial(Color(0.06f, 0.18f, 0.06f), Color(0.14f, 0.46f, 0.14f), Color(0.04f, 0.08f, 0.04f), 4.0f);
    glBegin(GL_TRIANGLES);
    glNormal3f(0.0f, 0.5f, 0.86f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(0.06f, 0.34f, 0.0f);
    glVertex3f(0.0f, 0.26f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(-0.06f, 0.34f, 0.0f);
    glVertex3f(0.0f, 0.26f, 0.0f);
    glEnd();

    const Color petals = utils::lerpColor(flower.petalColor, Color(0.88f, 0.76f, 0.24f), nightBlend * 0.25f);
    utils::setMaterial(petals, petals, Color(0.14f, 0.14f, 0.14f), 12.0f);
    glPushMatrix();
    glTranslatef(0.0f, 0.34f, 0.0f);
    glutSolidSphere(0.07f, 10, 8);
    glTranslatef(0.10f, 0.0f, 0.0f);
    glutSolidSphere(0.06f, 10, 8);
    glTranslatef(-0.20f, 0.0f, 0.0f);
    glutSolidSphere(0.06f, 10, 8);
    glTranslatef(0.10f, 0.08f, 0.0f);
    glutSolidSphere(0.06f, 10, 8);
    glTranslatef(0.0f, -0.16f, 0.0f);
    glutSolidSphere(0.06f, 10, 8);
    glPopMatrix();

    glPopMatrix();
}

void drawStone(const StoneInstance& stone) {
    const float baseY = terrainHeight(stone.position.x, stone.position.z);
    utils::setMaterial(Color(0.18f, 0.18f, 0.18f), Color(0.54f, 0.54f, 0.56f), Color(0.18f, 0.18f, 0.18f), 18.0f);
    glPushMatrix();
    glTranslatef(stone.position.x, baseY + stone.scale * 0.25f, stone.position.z);
    glScalef(stone.scale * 0.8f, stone.scale * 0.45f, stone.scale);
    glutSolidDodecahedron();
    glPopMatrix();
}

void drawGrassTuft(const Vec3& position, float scale, float swayAmount) {
    const float baseY = terrainHeight(position.x, position.z);
    const float bend = std::sin((position.x + position.z) * 0.12f + swayAmount * 0.08f) * 12.0f;

    utils::setMaterial(Color(0.10f, 0.22f, 0.08f), Color(0.24f, 0.60f, 0.18f), Color(0.05f, 0.05f, 0.05f), 4.0f);
    glPushMatrix();
    glTranslatef(position.x, baseY, position.z);
    glRotatef(bend, 0.0f, 0.0f, 1.0f);

    glBegin(GL_TRIANGLES);
    glNormal3f(0.0f, 0.2f, 1.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(0.10f * scale, 0.55f * scale, 0.0f);
    glVertex3f(0.0f, 0.42f * scale, 0.02f);

    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(-0.08f * scale, 0.48f * scale, 0.0f);
    glVertex3f(0.0f, 0.38f * scale, -0.02f);

    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(0.04f * scale, 0.62f * scale, 0.02f);
    glVertex3f(-0.02f * scale, 0.46f * scale, -0.02f);
    glEnd();

    glPopMatrix();
}

}  // namespace objects
