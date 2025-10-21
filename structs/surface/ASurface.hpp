#ifndef LAB3B_ASURFACE_HPP
#define LAB3B_ASURFACE_HPP

#include <optional>
#include <memory>
#include <vector>
#include <exception>
#include <iostream>
#include <cmath>

#include "../math/Vec3.hpp"
#include "../material/AMaterial.hpp"
#include "../material/MaterialSolid.hpp"
#include "../material//MaterialTextured.hpp"
#include "../transform/ITransform.hpp"
#include "../transform/Translate.hpp"
#include "../transform/Scale.hpp"
#include "../transform/RotateX.hpp"
#include "../transform/RotateY.hpp"
#include "../transform/RotateZ.hpp"
#include "../../libs/pugixml/src/pugixml.hpp"
#include "../geometry/Ray.hpp"
#include "../geometry/HitInfo.hpp"

using namespace std;

struct ASurface {
    unique_ptr<AMaterial> material;
    vector<unique_ptr<ITransform> > transforms;

    Mat4 objectToWorld = Mat4::identity();
    Mat4 worldToObject = Mat4::identity();
    Mat4 normalMatrix = Mat4::identity();

    virtual ~ASurface() = default;

    explicit ASurface(const pugi::xml_node &node) {
        if (const auto material_solid_node = node.child("material_solid"))
            material = make_unique<MaterialSolid>(material_solid_node);
        else if (const auto material_textured_node = node.child("material_textured"))
            material = make_unique<MaterialTextured>(material_textured_node);
        else {
            cerr << "Surface is missing a valid <material_solid> or <material_textured> child." << endl;
            throw invalid_argument{"Surface is missing a child."};
        }

        if (const auto transform_node = node.child("transform"))
            for (const auto &t: transform_node.children()) {
                string_view type = t.name();

                if (type == "translate")
                    transforms.push_back(make_unique<Translate>(t));
                else if (type == "scale")
                    transforms.push_back(make_unique<Scale>(t));
                else if (type == "rotateX")
                    transforms.push_back(make_unique<RotateX>(t));
                else if (type == "rotateY")
                    transforms.push_back(make_unique<RotateY>(t));
                else if (type == "rotateZ")
                    transforms.push_back(make_unique<RotateZ>(t));
                else {
                    cerr << "Unknown transform type: " << type << endl;
                    throw invalid_argument{"Unknown transform type."};
                }
            }

        for (const auto &transform: transforms)
            objectToWorld = objectToWorld * transform->getMatrix();

        for (const auto &transform: transforms)
            worldToObject = transform->getInverseMatrix() * worldToObject;

        // inverse transpose of object to world matrix
        normalMatrix = worldToObject.transposed();
    }

    [[nodiscard]] optional<HitInfo> hit(const Ray &ray) const {
        const Vec3 transformedOrigin = (worldToObject * Vec4{ray.origin, 1.f}).toVec3();
        const Vec3 transformedDirection = (worldToObject * Vec4{ray.direction, 0.f}).toVec3();
        const Ray transformedRay{transformedOrigin, transformedDirection, ray.t_min, ray.t_max};

        optional<HitInfo> transformedHit = hitInObjectSpace(transformedRay);
        if (!transformedHit)
            return nullopt;

        const Vec3 point = ray.getPoint(transformedHit->t);
        const Vec3 normal = (normalMatrix * Vec4{transformedHit->normal, 0.f}).toVec3().normalized();

        return HitInfo{transformedHit->t, point, normal, transformedHit->texCoords, material.get()};
    }

    [[nodiscard]] virtual optional<HitInfo> hitInObjectSpace(const Ray &ray) const = 0;
};

#endif
