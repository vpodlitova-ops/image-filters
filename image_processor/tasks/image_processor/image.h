#pragma once

#include "pixel.h"
#include <vector>
#include <string>

class Image {
protected:
    int width;
    int height;
    std::vector<std::vector<Pixel>> data;

public:
    Image(int w, int h);
    virtual ~Image() = default;

    int GetWidth() const;
    int GetHeight() const;
    Pixel GetPixel(int x, int y) const;
    void SetPixel(int x, int y, Pixel p);

    virtual Image Read(const std::string& path);
    virtual void Write(const std::string& path) const;
};