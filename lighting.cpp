#include "lighting.h"

#include "graphics.h"
#include "utils.h"
#include "weather.h"

#include <cmath>

namespace {

float twilightStrength(float nightBlend) {
    return 1.0f - utils::smoothStep(0.10f, 0.52f, std::fabs(nightBlend - 0.50f));
}

}  // namespace

void LightingSystem::initialize() const {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);
    glEnable(GL_LIGHT2);
    glEnable(GL_NORMALIZE);
    glShadeModel(GL_SMOOTH);
    glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_TRUE);
}

void LightingSystem::apply(const WeatherSystem& weather) const {
    const float night = weather.getNightBlend();
    const float day = weather.getDayBlend();
    const float rain = weather.getRainBlend();
    const float twilight = twilightStrength(night);

    const utils::Vec3 sun = weather.getSunPosition();
    const utils::Vec3 moon = weather.getMoonPosition();

    const GLfloat globalAmbient[] = {
        0.09f + 0.17f * day + 0.07f * twilight - 0.03f * rain,
        0.09f + 0.16f * day + 0.04f * twilight - 0.03f * rain,
        0.10f + 0.15f * day - 0.01f * twilight - 0.02f * rain,
        1.0f
    };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmbient);

    const utils::Color sunDiffuseBase = utils::lerpColor(
        utils::Color(1.00f, 0.96f, 0.84f),
        utils::Color(1.10f, 0.72f, 0.40f),
        twilight * 0.88f
    );
    const utils::Color sunSpecularBase = utils::lerpColor(
        utils::Color(1.00f, 0.98f, 0.90f),
        utils::Color(1.12f, 0.78f, 0.50f),
        twilight * 0.82f
    );
    const utils::Color sunAmbientBase = utils::lerpColor(
        utils::Color(0.07f, 0.07f, 0.06f),
        utils::Color(0.12f, 0.08f, 0.05f),
        twilight * 0.80f
    );

    const GLfloat sunPosition[] = {sun.x, sun.y, sun.z, 0.0f};
    const GLfloat sunDiffuse[] = {
        sunDiffuseBase.r * day * (1.0f - 0.26f * rain),
        sunDiffuseBase.g * day * (1.0f - 0.24f * rain),
        sunDiffuseBase.b * day * (1.0f - 0.18f * rain),
        1.0f
    };
    const GLfloat sunSpecular[] = {
        sunSpecularBase.r * day * (1.0f - 0.18f * rain),
        sunSpecularBase.g * day * (1.0f - 0.16f * rain),
        sunSpecularBase.b * day * (1.0f - 0.12f * rain),
        1.0f
    };
    const GLfloat sunAmbient[] = {sunAmbientBase.r, sunAmbientBase.g, sunAmbientBase.b, 1.0f};
    glLightfv(GL_LIGHT0, GL_POSITION, sunPosition);
    glLightfv(GL_LIGHT0, GL_AMBIENT, sunAmbient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, sunDiffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, sunSpecular);

    const GLfloat moonPosition[] = {moon.x, moon.y, moon.z, 0.0f};
    const GLfloat moonDiffuse[] = {
        0.26f * night,
        0.32f * night,
        0.50f * night,
        1.0f
    };
    const GLfloat moonSpecular[] = {
        0.38f * night,
        0.42f * night,
        0.58f * night,
        1.0f
    };
    const GLfloat moonAmbient[] = {0.00f, 0.01f, 0.02f, 1.0f};
    glLightfv(GL_LIGHT1, GL_POSITION, moonPosition);
    glLightfv(GL_LIGHT1, GL_AMBIENT, moonAmbient);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, moonDiffuse);
    glLightfv(GL_LIGHT1, GL_SPECULAR, moonSpecular);

    const GLfloat lanternPosition[] = {0.0f, 3.6f, 3.1f, 1.0f};
    const GLfloat lanternDiffuse[] = {
        0.05f + 0.38f * night,
        0.04f + 0.28f * night,
        0.02f + 0.12f * night,
        1.0f
    };
    const GLfloat lanternSpecular[] = {
        0.03f + 0.20f * night,
        0.03f + 0.15f * night,
        0.02f + 0.07f * night,
        1.0f
    };
    const GLfloat lanternAmbient[] = {0.0f, 0.0f, 0.0f, 1.0f};
    glLightfv(GL_LIGHT2, GL_POSITION, lanternPosition);
    glLightfv(GL_LIGHT2, GL_AMBIENT, lanternAmbient);
    glLightfv(GL_LIGHT2, GL_DIFFUSE, lanternDiffuse);
    glLightfv(GL_LIGHT2, GL_SPECULAR, lanternSpecular);

    const utils::Color fogBase = utils::lerpColor(weather.getSkyBottomColor(), weather.getSkyTopColor(), 0.28f);
    const GLfloat fogColor[] = {fogBase.r, fogBase.g, fogBase.b, 1.0f};
    glEnable(GL_FOG);
    glFogfv(GL_FOG_COLOR, fogColor);
    glFogi(GL_FOG_MODE, GL_EXP2);
    glFogf(GL_FOG_DENSITY, weather.getFogDensity());
    glHint(GL_FOG_HINT, GL_NICEST);
}
