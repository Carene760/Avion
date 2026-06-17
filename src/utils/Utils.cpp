#include "utils/Utils.h"
#include <string>
#include <sstream>
#include <vector>


Utils::Utils(){}

std::string Utils::toHour(float dt){
    int totalMs     = (int)(dt * 1000.0f);
        int ms          = totalMs % 1000;
        int totalSec    = totalMs / 1000;
        int ss          = totalSec % 60;
        int totalMin    = totalSec / 60;
        int mm          = totalMin % 60;
        int hh          = totalMin / 60;
        return std::to_string(hh) + ":" + std::to_string(mm) + ":" + std::to_string(ss) + ":" + std::to_string(ms);
}


float Utils::fromHour(const std::string& time)
{
    std::stringstream ss(time);

    int hh, mm, sec, ms;
    char colon;

    ss >> hh >> colon
       >> mm >> colon
       >> sec >> colon
       >> ms;

    return hh * 3600.0f
         + mm * 60.0f
         + sec
         + ms / 1000.0f;
}

std::vector<std::string> Utils::split(const std::string& str, char delimiter) {
    std::vector<std::string> tokens;
    std::stringstream ss(str);

    std::string item;

    while (std::getline(ss, item, delimiter)) {
        tokens.push_back(item);
    }

    return tokens;
}