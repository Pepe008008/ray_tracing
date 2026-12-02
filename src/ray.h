#pragma once
#include <vector>

struct Ray
{
    std::vector<float> origin = {0.0, 0.0, 0.0};
    std::vector<float> direction;
    std::vector<float> color;

    std::vector<float> render_cords;

    public:
        void random_ray();
        float get_norm();
        void normalize();

    private:
        bool get_render_cords(float x, float y, float z);

};
