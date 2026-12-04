#include <vector>
#include "object.h"
#pragma once

extern float EPSILON;

extern unsigned int WIDTH;
extern unsigned int HEIGHT;
extern float VIEWPORT_WIDTH;
extern float VIEWPORT_HEIGHT;
extern float FOCAL_LENGTH;

extern std::vector<float> CAMERA;

extern int RAY_COUNT;
extern int SAMPLES;
extern int RADIUS;
extern int REFLECTIONS;

extern std::vector<float> GRADIENT_START;
extern std::vector<float> GRADIENT_END;

extern std::vector<std::unique_ptr<Object>> objects;
void initialize_objects();

extern int FILTER_SIZE;
extern int FILTER_FREQUENCY;
