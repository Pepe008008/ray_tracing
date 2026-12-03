#pragma once
#include <vector>
#include <memory>

struct Object
{
    std::vector<float> position;
    std::vector<float> color;

    Object(std::vector<float> position, std::vector<float> color);

    virtual ~Object() = default;
    virtual float intersect(std::vector<float> origin, std::vector<float> direction) = 0;

};

struct Sphere : Object{
    float radius;

    Sphere(std::vector<float> position, std::vector<float> color, float radius);

    float intersect(std::vector<float> origin, std::vector<float> direction);
    std::vector<float> reflect(std::vector<float> origin, std::vector<float> direction);
};

