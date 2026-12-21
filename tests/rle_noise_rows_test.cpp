#include <iostream>

#include "rle.h"

// A run that spans more than one row must not make
// add_noise_rows read past the end of the runs, and each
// row must still hold exactly w pixels afterwards.
int main() {
    const int w = 4, h = 3;
    const ivec4 colour = {10, 20, 30, 255};
    Image image(std::vector<ivec4>(w * h, colour), w, h);
    Rle rle(image);
    // One run covering the whole image.
    rle.lengths = {w * h};
    rle.colours = {colour};

    rle.add_noise_rows(1.0);

    if (rle.lengths.size() != rle.colours.size()) {
        std::cerr << "lengths and colours differ in size\n";
        return 1;
    }
    size_t idx = 0;
    for (int j = 0; j < h; j++) {
        int row_len = 0;
        while (row_len < w && idx < rle.lengths.size()) {
            if (rle.lengths[idx] < 0) {
                std::cerr << "negative run length\n";
                return 1;
            }
            row_len += rle.lengths[idx++];
        }
        if (row_len != w) {
            std::cerr << "row " << j << " has " << row_len
                      << " pixels, expected " << w << "\n";
            return 1;
        }
    }
    if (idx != rle.lengths.size()) {
        std::cerr << "runs left over after the last row\n";
        return 1;
    }
    return 0;
}
