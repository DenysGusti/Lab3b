#ifndef LAB3B_DOFSETTINGS_HPP
#define LAB3B_DOFSETTINGS_HPP

#include "../libs/pugixml/src/pugixml.hpp"

using namespace std;

struct DOFSettings {
    float aperture{};
    float focusDistance{};
    uint64_t samples{};

    DOFSettings() = default;

    explicit DOFSettings(const pugi::xml_node &node) :
            aperture{node.child("aperture").text().as_float()},
            focusDistance{node.child("focus_distance").text().as_float()},
            samples{node.child("samples").text().as_ullong()} {}
};

#endif
