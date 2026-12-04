#include <vector>
#include <algorithm>
#include "filter.h"
#include "constants.h"

void filter(std::vector<std::vector<float>>& color_sum) {

    const auto original = color_sum;

    for (std::size_t index = 0; index < original.size(); index++) {

        int x = index % WIDTH;
        int y = index / WIDTH;

        std::vector<std::vector<float>> sorted_sums(3);

        for (int dx = -FILTER_SIZE; dx <= FILTER_SIZE; dx++) {
            for (int dy = -FILTER_SIZE; dy <= FILTER_SIZE; dy++) {

                int nx = x + dx;
                int ny = y + dy;

                if (nx < 0 || nx >= static_cast<int>(WIDTH) || ny < 0 || ny >= static_cast<int>(HEIGHT)) {continue;}

                int new_index = ny * WIDTH + nx;

                for (int i = 0; i < 3; i++) {
                    sorted_sums[i].push_back(original[new_index][i]);
                }
            }
        }

        for (int i = 0; i < 3; i++) {

            std::sort(sorted_sums[i].begin(), sorted_sums[i].end());

            std::size_t middle = sorted_sums[i].size() / 2;

            if (sorted_sums[i].size() % 2 == 1) {
                color_sum[index][i] = sorted_sums[i][middle];
            }
            else {
                color_sum[index][i] = (sorted_sums[i][middle - 1] + sorted_sums[i][middle]) / 2.0f;
            }
        }
    }
}