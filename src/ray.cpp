#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <vector>
#include <cmath>
#include "constants.h"
#include "ray.h"
#include "math.h"

Vector::Vector(std::vector<float> origin, std::vector<float> direction) : origin(origin), direction(direction){}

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

    if (view_x < 0.0f || WIDTH < view_x || view_y < 0.0f || HEIGHT < view_y){
        return false;
    } 

    render_cords = {view_x, view_y};
    return true;
}

Vector Ray::cos_random_ray(Vector normal){
    float u1 = static_cast <float> (rand()) /( static_cast <float> (RAND_MAX/1));
    float u2 = static_cast <float> (rand()) /( static_cast <float> (RAND_MAX/1));
    float angle = 2.0f * u2 * M_PI;

    float x = sqrt(u1)*cos(angle);
    float y = sqrt(u1)*sin(angle);
    float z = sqrt(1-u1);

    normal.direction = normalize(normal.direction);

    std::vector<float> A = {0.0f, 0.0f, 1.0f};

    if (std::abs(normal.direction[2]) > 0.999f){
        A = {0.0f, 1.0f, 0.0f};
    }

    std::vector<float> T = normalize(cross(A, normal.direction));
    std::vector<float> B = cross(normal.direction, T);
    std::vector<float> D = add(add(multiplyc(T, x), multiplyc(B, y)), multiplyc(normal.direction, z));

    std::vector<float> new_origin = add(normal.origin, multiplyc(normal.direction, EPSILON));
    Vector result = Vector(new_origin, D);
    return result;
}


Vector Ray::random_ray(){
    float x = -VIEWPORT_WIDTH/2.0f + static_cast <float> (rand()) /( static_cast <float> (RAND_MAX/VIEWPORT_WIDTH));
    float y = -VIEWPORT_HEIGHT/2.0f + static_cast <float> (rand()) /( static_cast <float> (RAND_MAX/VIEWPORT_HEIGHT));
    float z = FOCAL_LENGTH;

    bool valid_render_cords = false;
    while (!valid_render_cords){
        x = -VIEWPORT_WIDTH/2.0f + static_cast <float> (rand()) /( static_cast <float> (RAND_MAX/VIEWPORT_WIDTH));
        y = -VIEWPORT_HEIGHT/2.0f + static_cast <float> (rand()) /( static_cast <float> (RAND_MAX/VIEWPORT_HEIGHT));
        valid_render_cords = get_render_cords(x, y, z);
    }

    Vector vector = Vector({0,0,0}, normalize({x, y, z}));

    direction = normalize({x, y, z});
    return vector;
}

std::vector<float> Ray::simulate_ray(int reflect, std::vector<float> albedo, Vector normal){
    Vector ray = Vector({0,0,0}, {0,0,0});

    int max_reflections = SAMPLES;
    if (reflect == 0){
        max_reflections = 1;
    }

    std::vector<float> result_color = {0.0f, 0.0f, 0.0f};

    for (int i = 0; i < max_reflections; i++){
        if (reflect == 0){
            ray = random_ray();
        }

        else {
            ray = cos_random_ray(normal);
        }

        float min_distance = 1e6;
        bool intersection_exist = false;
        std::vector<float> sub_color;
        Object* intersection_object = nullptr;

        for (std::unique_ptr<Object>& object : objects){
            float dist = object->intersect_dist(ray.origin, ray.direction);
            if (dist > 0.0f && dist < min_distance){
                min_distance = dist;
                intersection_exist = true;
                intersection_object = object.get();
            }
        }

        if (intersection_exist){
            if (reflect >= REFLECTIONS){
                sub_color = {0.0f ,0.0f, 0.0f};
            }
            else{
                Vector new_normal = intersection_object->reflect_norm(ray.origin, ray.direction);
                sub_color = simulate_ray(reflect+1, intersection_object->albedo, new_normal);
            }
        }

        else{
            sub_color = {0.0f, 0.0f, 0.0f};
            float y_comb = 0.5f * (ray.direction[1] + 1.0f);

            if (ray.direction[0] >= 0.0f && ray.direction[1] <= 0.0f){
                sub_color = {255,255,255};
            }
            if (reflect == 0){
                sub_color = add(multiplyc(GRADIENT_START, 1.0-y_comb), multiplyc(GRADIENT_END, y_comb));
            }
        }
        
        sub_color = multiplyv(albedo, sub_color);
        result_color = add(result_color, sub_color);
    }
    result_color = multiplyc(result_color, 1.0f/max_reflections);
    
    if (reflect == 0){
        color = result_color;
    }
    return result_color;
}


