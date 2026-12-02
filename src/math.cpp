#include "constants.h"
#include "math.h"
#include <vector>
#include <cmath>

float norm(std::vector<float> v){
    float sum = 0;
    for (int i = 0; i < v.size(); i++){
        sum += i*i;
    }
    return sqrt(sum);
}

std::vector<float> normalize(std::vector<float> v){
    float norm_v = norm(v);
    for (int i = 0; i < v.size(); i++){
        v[i] /= norm_v;
    }
    return v;
}

std::vector<float> multiplyc(std::vector<float> v, float c){
    for (int i = 0; i < v.size(); i++){
        v[i] *= c;
    }
    return v;
}
std::vector<float> multiplyv(std::vector<float> v, std::vector<float> u){
    if (v.size() != u.size()){
        return v;
    }
    for (int i = 0; i < v.size(); i++){
        v[i] *= u[i];
    }
    return v;
}

std::vector<float> add(std::vector<float> v, std::vector<float> u){
    if (v.size() != u.size()){
        return v;
    }
    for (int i = 0; i < v.size(); i++){
        v[i] += u[i];
    }
    return v;
}

std::vector<float> sub(std::vector<float> v, std::vector<float> u){
    if (v.size() != u.size()){
        return v;
    }
    for (int i = 0; i < v.size(); i++){
        v[i] -= u[i];
    }
    return v;
}