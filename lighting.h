#pragma once

class WeatherSystem;

class LightingSystem {
public:
    void initialize() const;
    void apply(const WeatherSystem& weather) const;
};
