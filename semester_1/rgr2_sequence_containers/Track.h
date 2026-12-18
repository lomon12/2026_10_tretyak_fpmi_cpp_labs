#pragma once
#include <string>
#include <iostream>
#include <vector>

struct Track {
    int id;
    int duration;
    std::string title;
    std::vector<std::string> singers;
};
