#ifndef LAB3B_HITINFO_HPP
#define LAB3B_HITINFO_HPP

#include "../math/Vec3.hpp"
#include "../math/Vec2.hpp"
#include "../material/AMaterial.hpp"

struct HitInfo {
    float t{};
    Vec3 point;
    Vec3 normal;
    Vec2 texCoords;
    const AMaterial *material{};


    HitInfo() = default;

    HitInfo(const float t_,
            const Vec3 &point_,
            const Vec3 &normal_,
            const Vec2 &texCoords_,
            const AMaterial *const material_) :
            t{t_},
            point{point_},
            normal{normal_},
            texCoords{texCoords_},
            material{material_} {}
};

#endif
