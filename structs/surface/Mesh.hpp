#ifndef LAB3B_MESH_HPP
#define LAB3B_MESH_HPP

#include <string>
#include <memory>
#include <vector>
#include <fstream>

#include "ASurface.hpp"
#include "Triangle.hpp"

using namespace std;
namespace fs = filesystem;

struct Mesh : ASurface {
    string name;

    inline static fs::path objFolder;
    vector<Triangle> triangles;

    explicit Mesh(const pugi::xml_node &node) :
            ASurface{node},
            name{node.attribute("name").as_string()} {
        readMesh();
    }

    void readMesh() {
        const fs::path objFile = objFolder / name;
        if (!fs::exists(objFile)) {
            cerr << "OBJ file " << objFile << " doesn't exist!\n";
            throw runtime_error("OBJ file doesn't exist!");
        }

        ifstream file{objFile};
        if (!file) {
            cerr << "Failed to open OBJ file!\n";
            throw runtime_error{"Failed to open OBJ file!"};
        }

        vector<Vec3> tmpVertices(1);
        vector<Vec2> tmpTexCoords(1);
        vector<Vec3> tmpNormals(1);

        string line;
        while (getline(file, line)) {
            istringstream iss{line};
            string keyword;
            iss >> keyword;

            if (keyword == "v") {
                Vec3 v;
                iss >> v.x() >> v.y() >> v.z();
                tmpVertices.push_back(v);
            } else if (keyword == "vt") {
                Vec2 vt;
                iss >> vt.x() >> vt.y();
                tmpTexCoords.push_back(vt);
            } else if (keyword == "vn") {
                Vec3 vn;
                iss >> vn.x() >> vn.y() >> vn.z();
                tmpNormals.push_back(vn);
            } else if (keyword == "f") {
                vector<string> tokens;
                string token;
                while (iss >> token)
                    tokens.push_back(token);

                if (tokens.size() != 3)
                    throw runtime_error{"Only triangles are supported."};

                Triangle triangle;
                for (size_t i = 0; i < 3; ++i) {
                    auto &vertex = triangle.vertices[i];
                    istringstream tokenStream{tokens[i]};
                    string idxStr;
                    array<uint64_t, 3> idx{};  // v/vt/vn

                    for (size_t j = 0; getline(tokenStream, idxStr, '/'); ++j)
                        if (!idxStr.empty())
                            idx[j] = stoull(idxStr);

                    vertex.position = tmpVertices[idx[0]];
                    vertex.texCoords = (idx[1] ? tmpTexCoords[idx[1]] : Vec2{});
                    vertex.normal = (idx[2] ? tmpNormals[idx[2]] : Vec3{});
                }

                triangles.push_back(triangle);
            }
        }
    }

    [[nodiscard]] optional<HitInfo> hitInObjectSpace(const Ray &ray) const override {
        pair<float, HitInfo> closestHit{numeric_limits<float>::infinity(), {}};

        for (const auto &triange: triangles) {
            const Vec3 &v0 = triange.vertices[0].position;
            const Vec3 &v1 = triange.vertices[1].position;
            const Vec3 &v2 = triange.vertices[2].position;

            const Vec3 edge1 = v1 - v0;
            const Vec3 edge2 = v2 - v0;

            const Vec3 dir_cross_e2 = ray.direction.cross(edge2);
            const float det = edge1.dot(dir_cross_e2);

            if (abs(det) < 1e-6f)  // ray is parallel to triangle
                continue;

            const float invDet = 1.f / det;
            const Vec3 vec_v0_o = ray.origin - v0;
            const float u = invDet * vec_v0_o.dot(dir_cross_e2);

            if (u < 0.f || u > 1.f)
                continue;

            const Vec3 v0o_cross_e1 = vec_v0_o.cross(edge1);
            const float v = invDet * ray.direction.dot(v0o_cross_e1);

            if (v < 0.f || u + v > 1.f)
                continue;

            const float t = invDet * edge2.dot(v0o_cross_e1);
            if (!ray.contains(t) || t >= closestHit.first)
                continue;

            const float w = 1.f - u - v;
            const Vec3 point = ray.getPoint(t);

            const Vec3 &n0 = triange.vertices[0].normal;
            const Vec3 &n1 = triange.vertices[1].normal;
            const Vec3 &n2 = triange.vertices[2].normal;
            const Vec3 normal = n0 * w + n1 * u + n2 * v;

            const Vec2 &t0 = triange.vertices[0].texCoords;
            const Vec2 &t1 = triange.vertices[1].texCoords;
            const Vec2 &t2 = triange.vertices[2].texCoords;
            const Vec2 texCoords = t0 * w + t1 * u + t2 * v;

            closestHit = {t, HitInfo{t, point, normal, texCoords, material.get()}};
        }

        if (isinf(closestHit.first))
            return nullopt;
        return closestHit.second;
    }
};

#endif
