#pragma once
#include <string>
#include <optional>

class Instruction {
private:
    float time;
    std::optional<float> gammaX;
    std::optional<float> gammaY;

public:
    Instruction() = default;

    float getTime() const { return time; }

    std::optional<float> getGammaX() const { return gammaX; }
    std::optional<float> getGammaY() const { return gammaY; }

    void setTime(float dt) { time = dt; }

    void setGammaX(std::optional<float> gx) { gammaX = gx; }
    void setGammaY(std::optional<float> gy) { gammaY = gy; }
};