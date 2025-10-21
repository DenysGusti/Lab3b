#ifndef LAB3B_TRANSLATE_HPP
#define LAB3B_TRANSLATE_HPP

#include "ITransform.hpp"
#include "../math/Vec3.hpp"
#include "../../libs/pugixml/src/pugixml.hpp"

struct Translate : ITransform {
    Vec3 translate;

    explicit Translate(const pugi::xml_node &node) :
            translate{node} {}

    [[nodiscard]] Mat4 getMatrix() const override {
        return Mat4::translate(translate);
    }

    [[nodiscard]] Mat4 getInverseMatrix() const override {
        return Mat4::translate(-translate);
    }
};

#endif
