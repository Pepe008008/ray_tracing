#include "constants.h"
#include "object.h"
#include <vector>
#include <memory>

float EPSILON = 0.00000001f;

unsigned int WIDTH = 1280;
unsigned int HEIGHT = 720;

float VIEWPORT_HEIGHT = 2.0;
float VIEWPORT_WIDTH = VIEWPORT_HEIGHT * WIDTH / HEIGHT;
float FOCAL_LENGTH = 1.0;

int RAY_COUNT = 1000;
int SAMPLES = 5;
int RADIUS = 2;
int REFLECTIONS = 2;

std::vector<float> CAMERA = {0, 0, 0};

std::vector<float> GRADIENT_START = {0, 128, 255};
std::vector<float> GRADIENT_END = {232, 253, 255};

std::vector<std::unique_ptr<Object>> objects;

void initialize_objects(){
    objects.push_back(std::make_unique<Sphere>(std::vector<float>{0.0f,0.0f,10.0f}, std::vector<float>{1.0f, 0.0f, 0.0f}, 6.0f));
    objects.push_back(std::make_unique<Sphere>(std::vector<float>{5.0f,0.0f,10.0f}, std::vector<float>{0.0f, 1.0f, 0.0f}, 6.0f));
}

int FILTER_SIZE = 2;
int FILTER_FREQUENCY = 1000;