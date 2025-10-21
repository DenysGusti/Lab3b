#ifndef LAB3B_ROTATEZ_HPP
#define LAB3B_ROTATEZ_HPP

#include "ITransform.hpp"
#include "Rotate.hpp"
#include "../../libs/pugixml/src/pugixml.hpp"

struct RotateZ : ITransform {
    Rotate rotateZ;

    explicit RotateZ(const pugi::xml_node &node) :
            rotateZ{node} {}

    [[nodiscard]] Mat4 getMatrix() const override {
        return Mat4::rotateZ(rotateZ.theta * numbers::pi_v<float> / 180.f);
    }

    [[nodiscard]] Mat4 getInverseMatrix() const override {
        return Mat4::rotateZ(-rotateZ.theta * numbers::pi_v<float> / 180.f);
    }
};

#endif
