#pragma once

#include "image.h"
#include <string>

class BMPImage : public Image {
public:
    BMPImage();
    BMPImage(int w, int h);
    Image Read(const std::string& path) override;
    void Write(const std::string& path) const override;
};