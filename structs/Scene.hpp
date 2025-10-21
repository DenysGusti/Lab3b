#ifndef LAB3B_SCENE_HPP
#define LAB3B_SCENE_HPP

#include <string>
#include <iostream>
#include <random>

#include "camera/Camera.hpp"
#include "light/ALight.hpp"
#include "light/AmbientLight.hpp"
#include "light/PointLight.hpp"
#include "light/ParallelLight.hpp"
#include "light/SpotLight.hpp"
#include "surface/ASurface.hpp"
#include "surface/Sphere.hpp"
#include "surface/Mesh.hpp"
#include "../libs/pugixml/src/pugixml.hpp"
#include "ThreadPool.hpp"
#include "DOFSettings.hpp"
#include "FresnelSettings.hpp"
#include "SupersamplingSettings.hpp"

using namespace std;

struct Scene {
    static constexpr uint64_t CHANNELS = 3;
    static constexpr float BIAS_EPSILON = 0.0005f;

    string output_file;
    Vec3 background_color;
    Camera camera;
    vector<unique_ptr<ALight> > lights;
    vector<unique_ptr<ASurface> > surfaces;

    optional<DOFSettings> dofSettings;
    optional<FresnelSettings> fresnelSettings;
    optional<SupersamplingSettings> supersamplingSettings;

    explicit Scene(const pugi::xml_node &node)
            : output_file{node.attribute("output_file").as_string()},
              background_color{node.child("background_color")},
              camera{node.child("camera")} {

        const auto surfaces_node = node.child("surfaces");
        for (const auto &surface_node: surfaces_node.children()) {
            string_view type = surface_node.name();

            if (type == "sphere")
                surfaces.push_back(make_unique<Sphere>(surface_node));
            else if (type == "mesh")
                surfaces.push_back(make_unique<Mesh>(surface_node));
            else
                cout << "Unknown surface type: " << type;
        }

        const auto lights_node = node.child("lights");
        for (const auto &light_node: lights_node.children()) {
            string_view type = light_node.name();

            if (type == "ambient_light")
                lights.push_back(make_unique<AmbientLight>(light_node));
            else if (type == "point_light")
                lights.push_back(make_unique<PointLight>(light_node));
            else if (type == "parallel_light")
                lights.push_back(make_unique<ParallelLight>(light_node));
            else if (type == "spot_light")
                lights.push_back(make_unique<SpotLight>(light_node));
            else
                cout << "Unknown light type: {}" << type;
        }
    }

    [[nodiscard]] vector<uint8_t> raytracing() const {
        mutex pixel_mutex;
        vector<uint8_t> pixels(CHANNELS * camera.resolution.pixels());
        uint64_t progress{};

        {
            ThreadPool threadPool;

            for (uint64_t y = 0; y < camera.resolution.vertical; ++y)
                for (uint64_t x = 0; x < camera.resolution.horizontal; ++x)
                    threadPool.enqueue([x, y, &pixel_mutex, &pixels, &progress, this] {
                        computePixel(x, y, pixel_mutex, pixels, progress);
                    });
        }
        cout << '\n';
        return pixels;
    }

    void computePixel(const uint64_t x, const uint64_t y,
                      mutex &pixel_mutex, vector<uint8_t> &pixels, uint64_t &progress) const {
        const uint64_t percentStep = camera.resolution.pixels() / 100;

        const size_t flippedY = camera.resolution.vertical - 1 - y;
        const size_t idx = CHANNELS * (flippedY * camera.resolution.horizontal + x);

        Vec3 color;
        if (supersamplingSettings) {
            const auto sqrtSamples = static_cast<uint64_t>(sqrt(supersamplingSettings->samples));
            for (uint64_t i = 0; i < sqrtSamples; ++i)
                for (uint64_t j = 0; j < sqrtSamples; ++j) {
                    const auto dx = (static_cast<float>(i) + random01()) / static_cast<float>(sqrtSamples);
                    const auto dy = (static_cast<float>(j) + random01()) / static_cast<float>(sqrtSamples);

                    const auto jitter_x = static_cast<float>(x) + dx;
                    const auto jitter_y = static_cast<float>(y) + dy;

                    if (!dofSettings) {
                        const Ray ray = camera.getRayToPixel(jitter_x, jitter_y);
                        color += traceRayColor(ray);
                    } else {
                        const Ray centerRay = camera.getRayToPixel(jitter_x, jitter_y);
                        const Vec3 focusPoint = centerRay.getPoint(dofSettings->focusDistance);

                        for (uint64_t k = 0; k < dofSettings->samples; ++k) {
                            const Vec2 lensOffset = randomInUnitDisk() * (dofSettings->aperture * 0.5f);
                            const Vec3 origin = camera.position + Vec3{lensOffset.x(), lensOffset.y(), 0.f};
                            const Vec3 direction = (focusPoint - origin).normalized();
                            Ray ray{origin, direction};
                            color += traceRayColor(ray);
                        }
                    }
                }

            if (dofSettings)
                color /= static_cast<float>(supersamplingSettings->samples * dofSettings->samples);
            else
                color /= static_cast<float>(supersamplingSettings->samples);
        } else {
            if (!dofSettings) {
                const Ray ray = camera.getRayToPixel(static_cast<float>(x), static_cast<float>(y));
                color = traceRayColor(ray);
            } else {
                const Ray centerRay = camera.getRayToPixel(static_cast<float>(x), static_cast<float>(y));
                const Vec3 focusPoint = centerRay.getPoint(dofSettings->focusDistance);

                for (uint64_t i = 0; i < dofSettings->samples; ++i) {
                    const Vec2 lensOffset = randomInUnitDisk() * (dofSettings->aperture * 0.5f);
                    const Vec3 origin = camera.position + Vec3{lensOffset.x(), lensOffset.y(), 0.f};
                    const Vec3 direction = (focusPoint - origin).normalized();
                    Ray ray{origin, direction};
                    color += traceRayColor(ray);
                }
                color /= static_cast<float>(dofSettings->samples);
            }
        }

        const array<uint8_t, 3> bytes = color.toBytes();
        {
            scoped_lock<mutex> lock{pixel_mutex};
            for (size_t i = 0; i < bytes.size(); ++i)
                pixels[idx + i] = bytes[i];
            ++progress;

            if (progress % percentStep == 0)
                printProgressBar(static_cast<float>(progress) / static_cast<float>(camera.resolution.pixels()));
        }
    }

    [[nodiscard]] static Vec2 randomInUnitDisk() {
        static thread_local mt19937_64 gen(random_device{}());
        uniform_real_distribution<float> dist{-1.f, 1.f};

        while (true) {
            Vec2 p{dist(gen), dist(gen)};
            if (p.lengthSquared() < 1.f)
                return p;
        }
    }

    [[nodiscard]] static float random01() {
        static thread_local mt19937_64 gen(random_device{}());
        uniform_real_distribution<float> dist{0.f, 1.f};
        return dist(gen);
    }

    [[nodiscard]] Vec3 traceRayColor(const Ray &ray, uint64_t depth = 0) const {
        const optional<HitInfo> hit = getClosestHit(ray);
        if (!hit)
            return background_color;

        Vec3 color;
        for (const auto &light: lights) {
            const Vec3 lightVector = light->getLightVector(hit->point);
            const float maxDistance = (light->getPosition() - hit->point).length();
            const Ray shadowRay{hit->point, lightVector, BIAS_EPSILON, maxDistance};
            if (lightVector.zero() || !hitAnything(shadowRay)) {
                const float intensity = light->getIntensity(lightVector);
                color += intensity * hit->material->illuminate(-ray.direction, hit->normal, lightVector, light->color,
                                                               hit->texCoords);
            }
        }

        if (depth > camera.max_bounces.n)
            return color;

        Vec3 reflectedColor;
        if (hit->material->reflectance.r > 0.f) {
            const Vec3 reflectedDirection = ray.direction.reflect(hit->normal);
            const Ray reflectedRay{hit->point, reflectedDirection, BIAS_EPSILON};
            reflectedColor = traceRayColor(reflectedRay, depth + 1);
        }

        Vec3 refractedColor;
        if (hit->material->transmittance.t > 0.f) {
            const optional<Vec3> refractedDirection = getRefractedDirection(ray, *hit);

            if (refractedDirection) {
                const Ray refractedRay{hit->point, *refractedDirection, BIAS_EPSILON};
                refractedColor = traceRayColor(refractedRay, depth + 1);
            } else {
                const Vec3 reflectedDirection = ray.direction.reflect(hit->normal);
                const Ray reflectedRay{hit->point, reflectedDirection, BIAS_EPSILON};
                refractedColor = traceRayColor(reflectedRay, depth + 1);
            }
        }

        float r;
        float t;
        if (fresnelSettings && hit->material->refraction.iof > 0.f) {   // let iof be a flag
            // "Note: For Fresnel reflection reflactance and transmittance are not needed"
            r = getFresnelReflectance(ray, *hit);
            t = 1 - r;
        } else {
            r = hit->material->reflectance.r;
            t = hit->material->transmittance.t;
        }

        color *= 1.f - r - t;
        reflectedColor *= r;
        refractedColor *= t;

        // Beer's law
        if (fresnelSettings && ray.direction.dot(hit->normal) > 0.f) {   //  exiting
            const Vec3 attenuation{
                    exp(-fresnelSettings->absorption.r() * hit->t),
                    exp(-fresnelSettings->absorption.g() * hit->t),
                    exp(-fresnelSettings->absorption.b() * hit->t)
            };
            refractedColor *= attenuation;
        }

        return color + reflectedColor + refractedColor;
    }

    [[nodiscard]] static optional<Vec3> getRefractedDirection(const Ray &ray, const HitInfo &hit) {
        const bool exiting = ray.direction.dot(hit.normal) > 0.f;
        const Vec3 normal = exiting ? -hit.normal : hit.normal;

        const float eta = exiting ? hit.material->refraction.iof : (1.f / hit.material->refraction.iof);
        const float cos_theta_1 = -ray.direction.dot(normal);
        const float sin_2_theta_2 = eta * eta * (1.f - cos_theta_1 * cos_theta_1);

        if (sin_2_theta_2 > 1.f)    // total internal reflection
            return nullopt;

        const float cos_theta_2 = sqrt(1.f - sin_2_theta_2);
        const Vec3 refractedDirection = eta * ray.direction + (eta * cos_theta_1 - cos_theta_2) * normal;
        return {refractedDirection.normalized()};
    }

    [[nodiscard]] static float getFresnelReflectance(const Ray &ray, const HitInfo &hit) {
        const bool exiting = ray.direction.dot(hit.normal) > 0.f;
        const Vec3 normal = exiting ? -hit.normal : hit.normal;

        const float etaI = exiting ? hit.material->refraction.iof : 1.0f;
        const float etaT = exiting ? 1.0f : hit.material->refraction.iof;

        const float cosThetaI = -ray.direction.dot(normal);
        const float sinThetaI = sqrt(1.f - cosThetaI * cosThetaI);
        const float sinThetaT = etaI / etaT * sinThetaI;

        if (sinThetaT >= 1.f)    // total internal reflection
            return 1.f;

        const float cosThetaT = sqrt(1.f - sinThetaT * sinThetaT);

        const float rParallel = ((etaT * cosThetaI) - (etaI * cosThetaT)) /
                                ((etaT * cosThetaI) + (etaI * cosThetaT));
        const float rPerpendicular = ((etaI * cosThetaI) - (etaT * cosThetaT)) /
                                     ((etaI * cosThetaI) + (etaT * cosThetaT));

        return 0.5f * (rParallel * rParallel + rPerpendicular * rPerpendicular);
    }

    [[nodiscard]] optional<HitInfo> getClosestHit(const Ray &ray) const {
        pair<float, HitInfo> closestHit{numeric_limits<float>::infinity(), {}};
        for (const auto &surface: surfaces) {
            const optional<HitInfo> hitInfo = surface->hit(ray);

            if (hitInfo && hitInfo->t < closestHit.first && ray.contains(hitInfo->t))
                closestHit = {hitInfo->t, *hitInfo};
        }

        if (isinf(closestHit.first))
            return nullopt;
        return {closestHit.second};
    }

    [[nodiscard]] bool hitAnything(const Ray &ray) const {
        for (const auto &surface: surfaces) {
            const optional<HitInfo> hitInfo = surface->hit(ray);
            if (hitInfo && ray.contains(hitInfo->t))
                return true;
        }
        return false;
    }

    static void printProgressBar(const float progress) {
        const size_t barWidth = 50;
        const uint64_t pos = static_cast<int>(barWidth * progress);

        string bar;
        bar.reserve(barWidth + 20);

        bar += "\r[";
        for (int i = 0; i < barWidth; ++i) {
            if (i < pos)
                bar += "=";
            else if (i == pos)
                bar += ">";
            else
                bar += " ";
        }
        bar += "] " + to_string(static_cast<uint64_t>(progress * 100.f)) + '%';

        cout << bar << flush;
    }
};

#endif
