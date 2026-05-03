#include "image.h"
#include <stdexcept>
#include <algorithm>

Image::Image(int w, int h) : width(w), height(h) {
    for (int y = 0; y < height; y++) {
        std::vector<Pixel> row;
        for (int x = 0; x < width; x++) {
            row.push_back(Pixel());
        }
        data.push_back(row);
    }
}

int Image::GetWidth() const {
    return width;
}

int Image::GetHeight() const {
    return height;
}

Pixel Image::GetPixel(int x, int y) const {
    if (x < 0) {
        x = 0;
    }
    if (x >= width) {
        x = width - 1;
    }
    if (y < 0) {
        y = 0;
    }
    if (y >= height) {
        y = height - 1;
    }
    return data[y][x];
}

void Image::SetPixel(int x, int y, Pixel p) {
    data[y][x] = p;
}

Image Image::Read(const std::string& path) {
    throw std::runtime_error("Base Image cannot read file");
}

void Image::Write(const std::string& path) const {
    throw std::runtime_error("Base Image cannot write file");
}