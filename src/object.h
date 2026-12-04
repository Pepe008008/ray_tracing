#pragma once
#include <vector>
#include <memory>
#include <utility>
#include "ray.h"

struct Object
{
    std::vector<float> position;
    std::vector<float> albedo;

    Object(std::vector<float> position, std::vector<float> albedo);

    virtual ~Object() = default;
    virtual float intersect(std::vector<float> origin, std::vector<float> direction) = 0;
    virtual Vector reflect_norm(std::vector<float> origin, std::vector<float> direction) = 0;

    std::pair<bool, std::vector<float>> intersect_point(std::vector<float> origin,  std::vector<float> direction);
    float intersect_dist(std::vector<float> u, std::vector<float> v);


};

struct Sphere : Object{
    float radius;

    Sphere(std::vector<float> position, std::vector<float> albedo, float radius);

    float intersect(std::vector<float> origin, std::vector<float> direction);
    Vector reflect_norm(std::vector<float> origin, std::vector<float> direction);
};

