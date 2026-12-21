#include <iostream>

#include "rle.h"

// Encoding an image must give the runs of equal adjacent
// pixels, and decoding them must give back the image.
int main() {
    const ivec4 a = {1, 2, 3, 255};
    const ivec4 b = {4, 5, 6, 255};
    const std::vector<ivec4> pixels = {a, a, b, b, b, a};
    Image image(pixels, 3, 2);
    Rle rle(image);

    const std::vector<int> want_lengths = {2, 3, 1};
    if (rle.lengths != want_lengths ||
        rle.colours.size() != want_lengths.size()) {
        std::cerr << "got " << rle.lengths.size()
                  << " runs, expected 3\n";
        return 1;
    }
    const std::vector<ivec4> want_colours = {a, b, a};
    for (size_t i = 0; i < want_colours.size(); i++) {
        const ivec4& c = rle.colours[i];
        const ivec4& w = want_colours[i];
        if (c.r != w.r || c.g != w.g || c.b != w.b ||
            c.a != w.a) {
            std::cerr << "run " << i
                      << " has wrong colour\n";
            return 1;
        }
    }

    Image out = rle.to_image();
    if (out.data.size() != pixels.size()) {
        std::cerr << "decoded image has " << out.data.size()
                  << " pixels, expected " << pixels.size()
                  << "\n";
        return 1;
    }
    for (size_t i = 0; i < pixels.size(); i++) {
        if (out.data[i].r != pixels[i].r) {
            std::cerr << "pixel " << i << " differs\n";
            return 1;
        }
    }
    return 0;
}
