#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <vector>
#include "constants.h"
#include "ray.h"



std::vector<float> origin = {0,0,0};

bool Ray::get_render_cords(float x, float y, float z){
    if (z <= 0.0f){
        return false;
    }
    float view_x = x / z * FOCAL_LENGTH;
    float view_y = y / z * FOCAL_LENGTH;

    view_x += VIEWPORT_WIDTH / 2;
    view_y += VIEWPORT_HEIGHT / 2;

    view_x *= WIDTH / VIEWPORT_WIDTH;
    view_y *= HEIGHT / VIEWPORT_HEIGHT;

    if (view_x < 0 || WIDTH < view_x || view_y < 0 || HEIGHT < view_y){
        return false;
    } 

    render_cords = {view_x, view_y};
    return true;
}


void Ray::random_ray(){
    float x = -VIEWPORT_WIDTH/2.0f + static_cast <float> (rand()) /( static_cast <float> (RAND_MAX/VIEWPORT_WIDTH));
    float y = -VIEWPORT_HEIGHT/2.0f + static_cast <float> (rand()) /( static_cast <float> (RAND_MAX/VIEWPORT_HEIGHT));
    float z = FOCAL_LENGTH;

    get_render_cords(x, y, z);

    direction = {x, y, z};
    color = {255.0f *render_cords[0]/WIDTH, 255.0f *render_cords[1]/HEIGHT, 128.0f};
}
