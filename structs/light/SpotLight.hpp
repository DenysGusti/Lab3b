#ifndef LAB3B_SPOTLIGHT_HPP
#define LAB3B_SPOTLIGHT_HPP

#include "ALight.hpp"
#include "Falloff.hpp"

struct SpotLight : ALight {
    Vec3 position;
    Vec3 direction;
    Falloff falloff;

    Vec3 directionNormalized;

    explicit SpotLight(const pugi::xml_node &node) :
            ALight{node},
            position{node.child("position")},
            direction{node.child("direction")},
            falloff{node.child("falloff")},
            directionNormalized{direction.normalized()} {}

    [[nodiscard]] Vec3 getLightVector(const Vec3 &point) const override {
        return (position - point).normalized();
    }

    [[nodiscard]] Vec3 getPosition() const override {
        return position;
    }

    // taken from https://learnopengl.com/book/book_preview.pdf, page 147
    [[nodiscard]] float getIntensity(const Vec3 &L) const override {
        const float theta = max(directionNormalized.dot(-L), 0.f);
        return clamp((theta - falloff.outerCutoff) / falloff.epsilon, 0.f, 1.f);
    }
};

#endif
