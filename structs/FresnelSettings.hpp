#ifndef LAB3B_FRESNELSETTINGS_HPP
#define LAB3B_FRESNELSETTINGS_HPP

#include "../libs/pugixml/src/pugixml.hpp"
#include "math/Vec3.hpp"

using namespace std;

struct FresnelSettings {
    Vec3 absorption;

    FresnelSettings() = default;

    explicit FresnelSettings(const pugi::xml_node &node) :
            absorption{node.child("absorption")} {}
};

#endif
