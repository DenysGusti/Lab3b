#ifndef LAB3B_FALLOFF_HPP
#define LAB3B_FALLOFF_HPP

#include "../../libs/pugixml/src/pugixml.hpp"

struct Falloff {
    float alpha1{};
    float alpha2{};

    float innerCutoff{};
    float outerCutoff{};
    float epsilon{};

    explicit Falloff(const pugi::xml_node &node) :
            alpha1{node.attribute("alpha1").as_float()},
            alpha2{node.attribute("alpha2").as_float()},
            innerCutoff{cos(alpha1 * numbers::pi_v<float> / 180.f)},
            outerCutoff{cos(alpha2 * numbers::pi_v<float> / 180.f)},
            epsilon{innerCutoff - outerCutoff} {}
};

#endif
