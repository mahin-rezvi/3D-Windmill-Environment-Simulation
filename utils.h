#pragma once

#include "graphics.h"

#include <string>

namespace utils {

constexpr float kPi = 3.14159265358979323846f;
constexpr float kTwoPi = 6.28318530717958647692f;

struct Vec3 {
    float x;
    float y;
    float z;

    Vec3();
    Vec3(float xValue, float yValue, float zValue);

    Vec3 operator+(const Vec3& other) const;
    Vec3 operator-(const Vec3& other) const;
    Vec3 operator*(float scalar) const;
    Vec3 operator/(float scalar) const;
    Vec3& operator+=(const Vec3& other);
};

struct Color {
    float r;
    float g;
    float b;
    float a;

    Color();
    Color(float red, float green, float blue, float alpha = 1.0f);
};

float clamp(float value, float minValue, float maxValue);
float lerp(float start, float end, float t);
float smoothStep(float edge0, float edge1, float x);
float degToRad(float degrees);
float randomFloat(float minValue, float maxValue);

Vec3 normalize(const Vec3& value);
Vec3 cross(const Vec3& a, const Vec3& b);
float dot(const Vec3& a, const Vec3& b);
Vec3 lerpVec3(const Vec3& a, const Vec3& b, float t);
Color lerpColor(const Color& a, const Color& b, float t);

void setMaterial(const Color& ambient, const Color& diffuse, const Color& specular, float shininess);
void applyColor(const Color& color);
void drawText2D(float x, float y, const std::string& text, void* font = GLUT_BITMAP_8_BY_13);

void drawBox(float width, float height, float depth);
void drawSphere(float radius, int slices = 24, int stacks = 16);
void drawCylinder(float radius, float height, int slices);
void drawTaperedCylinder(float bottomRadius, float topRadius, float height, int slices);
void drawDisk(float radius, int slices);
void drawCone(float radius, float height, int slices);

void setNormal(const Vec3& normal);
void vertex(const Vec3& position);
void calculateShadowMatrix(float matrix[16], const float plane[4], const float lightPosition[4]);

}  // namespace utils
