#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#include <vector>
#include <iostream>

void drawCarpet(std::vector<unsigned char>& img, int x, int y, int size, int depth, int width) {
    if (depth == 0) {
        for (int i = 0; i < size; ++i)
            for (int j = 0; j < size; ++j) {
                int idx = ((y + j) * width + (x + i)) * 3;
                img[idx + 0] = 255;
                img[idx + 1] = 255;
                img[idx + 2] = 255;
            }
        return;
    }

    int newSize = size / 3;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (!(i == 1 && j == 1))
                drawCarpet(img, x + i * newSize, y + j * newSize, newSize, depth - 1, width);
}

int main() {
    int generation = 9;   // Change to your desired generation (e.g., 8 or 9)
    int size = 729;       // Image size in pixels (must be divisible by 3^generation)

    std::vector<unsigned char> img(size * size * 3, 0);
    drawCarpet(img, 0, 0, size, generation, size);

    stbi_write_png("sierpinski_vscode.png", size, size, 3, img.data(), size * 3);
    std::cout << "Saved: sierpinski_vscode.png\n";
    return 0;
}
