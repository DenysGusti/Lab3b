#ifndef LAB3B_ROTATEY_HPP
#define LAB3B_ROTATEY_HPP

#include "ITransform.hpp"
#include "Rotate.hpp"
#include "../../libs/pugixml/src/pugixml.hpp"

struct RotateY : ITransform {
    Rotate rotateY;

    explicit RotateY(const pugi::xml_node &node) :
            rotateY{node} {}

    [[nodiscard]] Mat4 getMatrix() const override {
        return Mat4::rotateY(rotateY.theta * numbers::pi_v<float> / 180.f);
    }

    [[nodiscard]] Mat4 getInverseMatrix() const override {
        return Mat4::rotateY(-rotateY.theta * numbers::pi_v<float> / 180.f);
    }
};

#endif
