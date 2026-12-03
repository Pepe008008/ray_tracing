#include "object.h"
#include "math.h"
#include <cmath>

Object::Object(std::vector<float> position, std::vector<float> color) : position(position), color(color){}

Sphere::Sphere(std::vector<float> position, std::vector<float> color, float radius) : Object(position, color), radius(radius){}

std::vector<float> Sphere::reflect(std::vector<float> origin, std::vector<float> direction){
    return {0.0f,0.0f,0.0f};
}

float Sphere::intersect(std::vector<float> origin, std::vector<float> direction){
    std::vector<float> new_center = sub(position, origin); 

    float a = norm_square(direction);
    float b = -2.0f * dot(direction, new_center);
    float c = norm_square(new_center) - radius*radius;

    float discriminant = b*b - 4*a*c;

    if (discriminant < 0.0f){
        return -1.0f;
    }

    float t1 = (-b - sqrt(discriminant)) / (2.0f * a);
    float t2 = (-b + sqrt(discriminant)) / (2.0f * a);

    if (t1 >= 0.0f) {
        return norm(multiplyc(direction, t1));
    }

    if (t2 >= 0.0f) {
        return norm(multiplyc(direction, t2));
    }

    return -1.0f;
}
