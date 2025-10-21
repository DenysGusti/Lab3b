#ifndef LAB3B_ROTATEX_HPP
#define LAB3B_ROTATEX_HPP

#include "ITransform.hpp"
#include "Rotate.hpp"
#include "../../libs/pugixml/src/pugixml.hpp"

struct RotateX : ITransform {
    Rotate rotateX;

    explicit RotateX(const pugi::xml_node &node) :
            rotateX{node} {}

    [[nodiscard]] Mat4 getMatrix() const override {
        return Mat4::rotateX(rotateX.theta * numbers::pi_v<float> / 180.f);
    }

    [[nodiscard]] Mat4 getInverseMatrix() const override {
        return Mat4::rotateX(-rotateX.theta * numbers::pi_v<float> / 180.f);
    }
};

#endif
