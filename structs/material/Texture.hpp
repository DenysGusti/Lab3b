#ifndef LAB3B_TEXTURE_HPP
#define LAB3B_TEXTURE_HPP

#define STB_IMAGE_IMPLEMENTATION

#include <string>
#include <filesystem>

#include "../../libs/pugixml/src/pugixml.hpp"
#include "../../libs/stb/stb_image.h"

using namespace std;
namespace fs = filesystem;

struct Texture {
    string name;

    inline static fs::path textureFolder;
    vector<float> data;
    int32_t width{};
    int32_t height{};
    int32_t channels{};

    explicit Texture(const pugi::xml_node &node) :
            name{node.attribute("name").as_string()} {
        readTexture();
    }

    void readTexture() {
        const fs::path textureFile = textureFolder / name;
        if (!fs::exists(textureFile)) {
            cerr << "Texture file " << textureFile << " doesn't exist!\n";
            throw runtime_error("Texture file doesn't exist!");
        }

        uint8_t *const img = stbi_load(textureFile.string().c_str(), &width, &height, &channels, 3);
        if (!img) {
            cerr << "Failed to open texture file!\n";
            throw runtime_error{"Failed to open texture file!"};
        }
        data.assign(img, img + width * height * 3);
        stbi_image_free(img);

        const float inv = 1.f / 255.f;
        for (auto &pixel: data)
            pixel *= inv;
    }

    [[nodiscard]] Vec3 sample(const Vec2 &texCoords) const {
        auto x = static_cast<int32_t>(texCoords.u() * static_cast<float>(width)) % width;
        auto y = static_cast<int32_t>(texCoords.v() * static_cast<float>(height)) % height;

        x = clamp(x, 0, width - 1);
        y = clamp(y, 0, height - 1);

        const size_t index = (y * width + x) * 3;

        return Vec3{data[index + 0], data[index + 1], data[index + 2]};
    }
};

#endif
