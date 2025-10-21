#ifndef LAB3B_ITRANSFORM_HPP
#define LAB3B_ITRANSFORM_HPP

struct ITransform {
    virtual ~ITransform() = default;

    [[nodiscard]] virtual Mat4 getMatrix() const = 0;

    [[nodiscard]] virtual Mat4 getInverseMatrix() const = 0;
};

#endif
