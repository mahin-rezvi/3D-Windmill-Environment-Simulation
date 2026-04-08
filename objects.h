#pragma once

#include <vector>

#include "utils.h"

namespace objects {

struct TreeInstance {
    utils::Vec3 position;
    float scale;
    float crownScale;
    float trunkLean;
    int variant;
    float hueShift;
    float phase;
};

struct HouseInstance {
    utils::Vec3 position;
    float rotation;
    float scale;
    utils::Color wallColor;
    utils::Color roofColor;
    bool chimney;
};

struct CloudInstance {
    utils::Vec3 position;
    float scale;
    float speedMultiplier;
};

struct StarInstance {
    utils::Vec3 position;
    float size;
    float phase;
};

struct StoneInstance {
    utils::Vec3 position;
    float scale;
};

struct FlowerInstance {
    utils::Vec3 position;
    float scale;
    utils::Color petalColor;
};

float terrainHeight(float x, float z);
utils::Vec3 terrainNormal(float x, float z);

void drawTerrain(int halfSize, int steps, float nightBlend, float rainBlend);
void drawFoundationBase(float nightBlend, float rainBlend);
void drawRoadNetwork();
void drawFenceLoop(float width, float depth);
void drawHills(float nightBlend, float rainBlend);
void drawUtilityPoles(float nightBlend);

void drawWindmill(float bladeAngleDegrees, float swayHint, float nightBlend);
void drawWindmillShadowCaster(float bladeAngleDegrees);

void drawTree(const TreeInstance& tree, float swayAmount, float nightBlend);
void drawTreeShadowCaster(const TreeInstance& tree, float swayAmount);

void drawHouse(const HouseInstance& house, float nightBlend);
void drawHouseShadowCaster(const HouseInstance& house);

void drawCloud(const CloudInstance& cloud, float cloudOffset, float rainBlend, float nightBlend);
void drawStars(const std::vector<StarInstance>& stars, float twinkleTime, float nightBlend);
void drawSunAndMoon(float dayBlend, float nightBlend, const utils::Vec3& sunPosition, const utils::Vec3& moonPosition);

void drawFlowerPatch(const FlowerInstance& flower, float nightBlend);
void drawStone(const StoneInstance& stone);
void drawGrassTuft(const utils::Vec3& position, float scale, float swayAmount);

}  // namespace objects
