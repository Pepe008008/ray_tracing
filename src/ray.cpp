#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <vector>
#include <cmath>
#include "constants.h"
#include "ray.h"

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

float Ray::get_norm(){
    float dx, dy, dz;
    dx = direction[0] - origin[0];
    dy = direction[1] - origin[1];
    dz = direction[2] - origin[2];
    return sqrt(dx*dx + dy*dy + dz*dz);
}

void Ray::normalize(){
    float norm = get_norm();
    for (int i = 0; i < 3; i++){
        direction[i] = origin[i] + (direction[i] - origin[i])/norm;
    }
}


void Ray::random_ray(){
    float x = -VIEWPORT_WIDTH/2.0f + static_cast <float> (rand()) /( static_cast <float> (RAND_MAX/VIEWPORT_WIDTH));
    float y = -VIEWPORT_HEIGHT/2.0f + static_cast <float> (rand()) /( static_cast <float> (RAND_MAX/VIEWPORT_HEIGHT));
    float z = FOCAL_LENGTH;

    bool valid_render_cords = false;
    while (!valid_render_cords){
        x = -VIEWPORT_WIDTH/2.0f + static_cast <float> (rand()) /( static_cast <float> (RAND_MAX/VIEWPORT_WIDTH));
        y = -VIEWPORT_HEIGHT/2.0f + static_cast <float> (rand()) /( static_cast <float> (RAND_MAX/VIEWPORT_HEIGHT));
        valid_render_cords = get_render_cords(x, y, z);
    }

    direction = {x, y, z};
    normalize();

    float y_comb = 0.5*direction[1] + 1.0;
    color = {0.0f, 0.0f, 0.0f};
    for (int i = 0; i < 3; i++){
        color[i] = (1.0-y_comb)*GRADIENT_START[i] + y_comb*GRADIENT_END[i];
    }
}
