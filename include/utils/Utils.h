#pragma once
#include <string>
#include <vector>


class Utils{
    private:
        Utils();

    public:
        static std::string toHour(float dt);
        static float fromHour(const std::string& time);
        static std::vector<std::string> split(const std::string& str, char delimiter);
};