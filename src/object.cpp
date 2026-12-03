#include "object.h"
#include "math.h"
#include "ray.h"
#include <cmath>
#include <vector>

Object::Object(std::vector<float> position, std::vector<float> albedo) : position(position), albedo(albedo){}

std::pair<bool, std::vector<float>> Object::intersect_point(std::vector<float> origin,  std::vector<float> direction){
    float t = intersect(origin, direction);
    bool intersection_exist = true;
    if (t <= 0){
        intersection_exist = false;
    }
    return {intersection_exist, add(origin, multiplyc(direction, t))};
}

float Object::intersect_dist(std::vector<float> origin, std::vector<float> direction){
    std::pair<bool, std::vector<float>> intersection_result = intersect_point(origin, direction);
    if (!intersection_result.first){
        return -1.0f;
    } 

    return norm(sub(origin, intersection_result.second));
}

Sphere::Sphere(std::vector<float> position, std::vector<float> albedo, float radius) : Object(position, albedo), radius(radius){}

Vector Sphere::reflect_norm(std::vector<float> origin, std::vector<float> direction){
    std::vector<float> impact_point = intersect_point(origin, direction).second;
    std::vector<float> norm_direction = sub(impact_point, position);
    Vector reflect_vector(impact_point, norm_direction);
    return reflect_vector;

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
        return t1;
    }

    if (t2 >= 0.0f) {
        return t2;
    }

    return -1.0f;
}
