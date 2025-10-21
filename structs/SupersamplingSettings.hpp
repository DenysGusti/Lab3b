#ifndef LAB3B_SUPERSAMPLINGSETTINGS_HPP
#define LAB3B_SUPERSAMPLINGSETTINGS_HPP

#include "../libs/pugixml/src/pugixml.hpp"

using namespace std;

struct SupersamplingSettings {
    uint64_t samples{};

    SupersamplingSettings() = default;

    explicit SupersamplingSettings(const pugi::xml_node &node) :
            samples{node.child("samples").text().as_ullong()} {}
};

#endif
