#pragma once
#include <vector>

struct Vector
{
    Vector(std::vector<float> origin, std::vector<float> direction);
    
    std::vector<float> origin = {0.0f, 0.0f, 0.0f};
    std::vector<float> direction;
};

struct Ray
{
    std::vector<float> origin = {0.0, 0.0, 0.0};
    std::vector<float> direction;
    std::vector<float> color;

    std::vector<float> render_cords;

    public:
        std::vector<float> simulate_ray(int reflect = 0, std::vector<float> albedo = {1.0f, 1.0f, 1.0f}, Vector normal = Vector({0,0,0}, {0,0,1}));

    private:
        bool get_render_cords(float x, float y, float z);
        Vector cos_random_ray(Vector normal);
        Vector random_ray();


};

