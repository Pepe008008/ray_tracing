#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <vector>
#include "constants.h"
#include "ray.h"
#include "math.h"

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

    bool valid_render_cords = false;
    while (!valid_render_cords){
        x = -VIEWPORT_WIDTH/2.0f + static_cast <float> (rand()) /( static_cast <float> (RAND_MAX/VIEWPORT_WIDTH));
        y = -VIEWPORT_HEIGHT/2.0f + static_cast <float> (rand()) /( static_cast <float> (RAND_MAX/VIEWPORT_HEIGHT));
        valid_render_cords = get_render_cords(x, y, z);
    }

    direction = normalize({x, y, z});

    float min_distance = 1e6;
    bool intersection_exist = false;
    for (std::unique_ptr<Object>& object : objects){
        float dist = object->intersect_dist(CAMERA, direction);
        if (dist > 0.0f && dist < min_distance){
            min_distance = dist;
            color = object->albedo;
            intersection_exist = true;
        }
    }

    if (intersection_exist){
        return;
    }

    float y_comb = 0.5*direction[1] + FOCAL_LENGTH/VIEWPORT_HEIGHT;
    color = add(multiplyc(GRADIENT_START, 1.0-y_comb), multiplyc(GRADIENT_END, y_comb));
}


Vector::Vector(std::vector<float> origin, std::vector<float> direction) : origin(origin), direction(direction){}
