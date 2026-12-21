#include <iostream>

#include "rle.h"

// After add_noise the runs must still add up to exactly
// w * h pixels, whatever the noise does to each run.
int main() {
    const int w = 7, h = 6;
    Image image(w, h);
    for (double stddev = 1.0; stddev <= 20.0;
         stddev += 1.0) {
        Rle rle(image);
        // One run per pixel.
        rle.lengths = std::vector<int>(w * h, 1);
        rle.colours = std::vector<ivec4>(w * h);

        rle.add_noise(stddev);

        int total = 0;
        for (int length : rle.lengths) {
            if (length < 0) {
                std::cerr << "negative run length\n";
                return 1;
            }
            total += length;
        }
        if (total != w * h) {
            std::cerr << "stddev " << stddev
                      << ": runs add up to " << total
                      << ", expected " << w * h << "\n";
            return 1;
        }
    }
    return 0;
}
