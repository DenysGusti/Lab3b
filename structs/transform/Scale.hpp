#ifndef LAB3B_SCALE_HPP
#define LAB3B_SCALE_HPP

#include "ITransform.hpp"
#include "../math/Vec3.hpp"
#include "../../libs/pugixml/src/pugixml.hpp"

struct Scale : ITransform {
    Vec3 scale;

    explicit Scale(const pugi::xml_node &node) :
            scale{node} {}

    [[nodiscard]] Mat4 getMatrix() const override {
        return Mat4::scale(scale);
    }

    [[nodiscard]] Mat4 getInverseMatrix() const override {
        return Mat4::scale(scale.inverse());
    }
};

#endif
