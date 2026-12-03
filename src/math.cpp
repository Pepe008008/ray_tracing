#include "constants.h"
#include "math.h"
#include <vector>
#include <cmath>

float norm_square(std::vector<float> v){
    float sum = 0;
    for (int i = 0; i < (int)v.size(); i++){
        sum += v[i]*v[i];
    }
    return sum;
}

float norm(std::vector<float> v){
    return sqrt(norm_square(v));
}

std::vector<float> normalize(std::vector<float> v){
    float norm_v = norm(v);
    for (int i = 0; i < (int)v.size(); i++){
        v[i] /= norm_v;
    }
    return v;
}

std::vector<float> multiplyc(std::vector<float> v, float c){
    for (int i = 0; i < (int)v.size(); i++){
        v[i] *= c;
    }
    return v;
}
std::vector<float> multiplyv(std::vector<float> v, std::vector<float> u){
    if (v.size() != u.size()){
        return v;
    }
    for (int i = 0; i < (int)v.size(); i++){
        v[i] *= u[i];
    }
    return v;
}

std::vector<float> add(std::vector<float> v, std::vector<float> u){
    if (v.size() != u.size()){
        return v;
    }
    for (int i = 0; i < (int)v.size(); i++){
        v[i] += u[i];
    }
    return v;
}

std::vector<float> sub(std::vector<float> v, std::vector<float> u){
    if (v.size() != u.size()){
        return v;
    }
    for (int i = 0; i < (int)v.size(); i++){
        v[i] -= u[i];
    }
    return v;
}

float dot(std::vector<float> v, std::vector<float> u){
    float sum = 0;
    if (v.size() != u.size()){
        return 0;
    }
    for (int i = 0; i < (int)v.size(); i++){
        sum += v[i] * u[i];
    }
    return sum;
}