#ifndef LAB3B_MATERIALTEXTURED_HPP
#define LAB3B_MATERIALTEXTURED_HPP

#include "AMaterial.hpp"
#include "Texture.hpp"

struct MaterialTextured : AMaterial {
    Texture texture;

    explicit MaterialTextured(const pugi::xml_node &node) :
            AMaterial{node},
            texture{node.child("texture")} {}

    [[nodiscard]] Vec3 getColor(const Vec2 &texCoords) const override {
        const float u = texCoords.x() - floor(texCoords.x());
        const float v = texCoords.y() - floor(texCoords.y());
        return texture.sample(Vec2{u, v});
    }
};

#endif
