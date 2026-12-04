#pragma once
#include "constants.h"
#include<vector>

float norm_square(std::vector<float> v);
float norm(std::vector<float> v);
std::vector<float> normalize(std::vector<float> v);
std::vector<float> multiplyc(std::vector<float> v, float c);
std::vector<float> multiplyv(std::vector<float> v, std::vector<float> u);
std::vector<float> add(std::vector<float> v, std::vector<float> u);
std::vector<float> sub(std::vector<float> v, std::vector<float> u);
float dot(std::vector<float> v, std::vector<float> u);
std::vector<float> cross(std::vector<float> v, std::vector<float> u);
