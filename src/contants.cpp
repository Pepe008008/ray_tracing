#include "constants.h"
#include <vector>

unsigned int WIDTH = 800;
unsigned int HEIGHT = 600;

float VIEWPORT_HEIGHT = 2.0;
float VIEWPORT_WIDTH = VIEWPORT_HEIGHT * WIDTH / HEIGHT;
float FOCAL_LENGTH = 1.0;

int RAY_COUNT = 10;
int RADIUS = 5;

std::vector<float> CAMERA = {0, 0, 0};
