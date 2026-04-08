#include "utils.h"

#include <algorithm>
#include <cmath>
#include <random>

namespace {

std::mt19937& rng() {
    static std::mt19937 engine(1337u);
    return engine;
}

}  // namespace

namespace utils {

Vec3::Vec3() : x(0.0f), y(0.0f), z(0.0f) {}

Vec3::Vec3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}

Vec3 Vec3::operator+(const Vec3& other) const {
    return Vec3(x + other.x, y + other.y, z + other.z);
}

Vec3 Vec3::operator-(const Vec3& other) const {
    return Vec3(x - other.x, y - other.y, z - other.z);
}

Vec3 Vec3::operator*(float scalar) const {
    return Vec3(x * scalar, y * scalar, z * scalar);
}

Vec3 Vec3::operator/(float scalar) const {
    return Vec3(x / scalar, y / scalar, z / scalar);
}

Vec3& Vec3::operator+=(const Vec3& other) {
    x += other.x;
    y += other.y;
    z += other.z;
    return *this;
}

Color::Color() : r(0.0f), g(0.0f), b(0.0f), a(1.0f) {}

Color::Color(float red, float green, float blue, float alpha) : r(red), g(green), b(blue), a(alpha) {}

float clamp(float value, float minValue, float maxValue) {
    return std::max(minValue, std::min(value, maxValue));
}

float lerp(float start, float end, float t) {
    return start + (end - start) * clamp(t, 0.0f, 1.0f);
}

float smoothStep(float edge0, float edge1, float x) {
    const float t = clamp((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

float degToRad(float degrees) {
    return degrees * (kPi / 180.0f);
}

float randomFloat(float minValue, float maxValue) {
    std::uniform_real_distribution<float> distribution(minValue, maxValue);
    return distribution(rng());
}

Vec3 normalize(const Vec3& value) {
    const float length = std::sqrt(value.x * value.x + value.y * value.y + value.z * value.z);
    if (length < 1.0e-6f) {
        return Vec3(0.0f, 1.0f, 0.0f);
    }
    return Vec3(value.x / length, value.y / length, value.z / length);
}

Vec3 cross(const Vec3& a, const Vec3& b) {
    return Vec3(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    );
}

float dot(const Vec3& a, const Vec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vec3 lerpVec3(const Vec3& a, const Vec3& b, float t) {
    return Vec3(lerp(a.x, b.x, t), lerp(a.y, b.y, t), lerp(a.z, b.z, t));
}

Color lerpColor(const Color& a, const Color& b, float t) {
    return Color(lerp(a.r, b.r, t), lerp(a.g, b.g, t), lerp(a.b, b.b, t), lerp(a.a, b.a, t));
}

void setMaterial(const Color& ambient, const Color& diffuse, const Color& specular, float shininess) {
    const GLfloat ambientValues[] = {ambient.r, ambient.g, ambient.b, ambient.a};
    const GLfloat diffuseValues[] = {diffuse.r, diffuse.g, diffuse.b, diffuse.a};
    const GLfloat specularValues[] = {specular.r, specular.g, specular.b, specular.a};

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambientValues);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diffuseValues);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specularValues);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess);
}

void applyColor(const Color& color) {
    glColor4f(color.r, color.g, color.b, color.a);
}

void drawText2D(float x, float y, const std::string& text, void* font) {
    glRasterPos2f(x, y);
    for (const char character : text) {
        glutBitmapCharacter(font, character);
    }
}

void drawBox(float width, float height, float depth) {
    glPushMatrix();
    glScalef(width, height, depth);
    glutSolidCube(1.0f);
    glPopMatrix();
}

void drawSphere(float radius, int slices, int stacks) {
    glutSolidSphere(radius, slices, stacks);
}

void drawCylinder(float radius, float height, int slices) {
    drawTaperedCylinder(radius, radius, height, slices);
}

void drawTaperedCylinder(float bottomRadius, float topRadius, float height, int slices) {
    const float slope = (bottomRadius - topRadius) / std::max(height, 0.001f);

    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= slices; ++i) {
        const float angle = static_cast<float>(i) / static_cast<float>(slices) * kTwoPi;
        const float cosAngle = std::cos(angle);
        const float sinAngle = std::sin(angle);
        const Vec3 normal = normalize(Vec3(cosAngle, slope, sinAngle));
        glNormal3f(normal.x, normal.y, normal.z);
        glVertex3f(bottomRadius * cosAngle, 0.0f, bottomRadius * sinAngle);
        glVertex3f(topRadius * cosAngle, height, topRadius * sinAngle);
    }
    glEnd();

    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    for (int i = 0; i <= slices; ++i) {
        const float angle = static_cast<float>(slices - i) / static_cast<float>(slices) * kTwoPi;
        glVertex3f(bottomRadius * std::cos(angle), 0.0f, bottomRadius * std::sin(angle));
    }
    glEnd();

    if (topRadius > 0.001f) {
        glBegin(GL_TRIANGLE_FAN);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(0.0f, height, 0.0f);
        for (int i = 0; i <= slices; ++i) {
            const float angle = static_cast<float>(i) / static_cast<float>(slices) * kTwoPi;
            glVertex3f(topRadius * std::cos(angle), height, topRadius * std::sin(angle));
        }
        glEnd();
    }
}

void drawDisk(float radius, int slices) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(0.0f, 0.0f, 0.0f);
    for (int i = 0; i <= slices; ++i) {
        const float angle = static_cast<float>(i) / static_cast<float>(slices) * kTwoPi;
        glVertex3f(radius * std::cos(angle), 0.0f, radius * std::sin(angle));
    }
    glEnd();
}

void drawCone(float radius, float height, int slices) {
    drawTaperedCylinder(radius, 0.001f, height, slices);
}

void setNormal(const Vec3& normal) {
    glNormal3f(normal.x, normal.y, normal.z);
}

void vertex(const Vec3& position) {
    glVertex3f(position.x, position.y, position.z);
}

void calculateShadowMatrix(float matrix[16], const float plane[4], const float lightPosition[4]) {
    const float dotProduct = plane[0] * lightPosition[0] +
                             plane[1] * lightPosition[1] +
                             plane[2] * lightPosition[2] +
                             plane[3] * lightPosition[3];

    matrix[0] = dotProduct - lightPosition[0] * plane[0];
    matrix[4] = 0.0f - lightPosition[0] * plane[1];
    matrix[8] = 0.0f - lightPosition[0] * plane[2];
    matrix[12] = 0.0f - lightPosition[0] * plane[3];

    matrix[1] = 0.0f - lightPosition[1] * plane[0];
    matrix[5] = dotProduct - lightPosition[1] * plane[1];
    matrix[9] = 0.0f - lightPosition[1] * plane[2];
    matrix[13] = 0.0f - lightPosition[1] * plane[3];

    matrix[2] = 0.0f - lightPosition[2] * plane[0];
    matrix[6] = 0.0f - lightPosition[2] * plane[1];
    matrix[10] = dotProduct - lightPosition[2] * plane[2];
    matrix[14] = 0.0f - lightPosition[2] * plane[3];

    matrix[3] = 0.0f - lightPosition[3] * plane[0];
    matrix[7] = 0.0f - lightPosition[3] * plane[1];
    matrix[11] = 0.0f - lightPosition[3] * plane[2];
    matrix[15] = dotProduct - lightPosition[3] * plane[3];
}

}  // namespace utils
