#include "bmp.h"

#include <fstream>
#include <stdexcept>
#include <cstdint>

#pragma pack(push, 1)

const double MAX_COLOR = 255.0;
const uint16_t SIGNATURE = 0x4D42;
const uint16_t BITS_PER_PIXEL = 24;

struct BMPFileHeader {
    uint16_t signature;
    uint32_t fileSize;
    uint32_t reserved;
    uint32_t dataOffset;
};

struct BMPInfoHeader {
    uint32_t headerSize;
    int32_t width;
    int32_t height;
    uint16_t planes;
    uint16_t bitsPerPixel;
    uint32_t compression;
    uint32_t imageSize;
    int32_t xPixelsPerM;
    int32_t yPixelsPerM;
    uint32_t colorsUsed;
    uint32_t colorsImportant;
};

#pragma pack(pop)

BMPImage::BMPImage() : Image(0, 0) {
}

BMPImage::BMPImage(int w, int h) : Image(w, h) {
}

Image BMPImage::Read(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл");
    }
    BMPFileHeader file_header;
    BMPInfoHeader info_header;
    file.read(reinterpret_cast<char*>(&file_header), sizeof(file_header));
    file.read(reinterpret_cast<char*>(&info_header), sizeof(info_header));
    if (file_header.signature != SIGNATURE) {
        file.close();
        throw std::runtime_error("Это не BMP файл");
    }
    width = info_header.width;
    height = std::abs(info_header.height);
    data.clear();
    for (int y = 0; y < height; ++y) {
        std::vector<Pixel> row;
        for (int x = 0; x < width; ++x) {
            row.push_back(Pixel());
        }
        data.push_back(row);
    }
    int row_size = width * 3;
    int padding = (4 - (row_size % 4)) % 4;
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            unsigned char b = 0;
            unsigned char g = 0;
            unsigned char r = 0;
            file.read(reinterpret_cast<char*>(&b), 1);
            file.read(reinterpret_cast<char*>(&g), 1);
            file.read(reinterpret_cast<char*>(&r), 1);
            Pixel p(r / MAX_COLOR, g / MAX_COLOR, b / MAX_COLOR);
            SetPixel(x, height - y - 1, p);
        }
        file.ignore(padding);
    }
    return *this;
}
void BMPImage::Write(const std::string& path) const {
    std::ofstream file(path, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл для записи");
    }
    int row_size = width * 3;
    int padding = (4 - (row_size % 4)) % 4;
    BMPFileHeader file_header;
    BMPInfoHeader info_header;
    file_header.signature = SIGNATURE;
    file_header.dataOffset = sizeof(BMPFileHeader) + sizeof(BMPInfoHeader);
    file_header.fileSize = file_header.dataOffset + (row_size + padding) * height;
    file_header.reserved = 0;
    info_header.headerSize = sizeof(BMPInfoHeader);
    info_header.width = width;
    info_header.height = height;
    info_header.planes = 1;
    info_header.bitsPerPixel = BITS_PER_PIXEL;
    info_header.compression = 0;
    info_header.imageSize = (row_size + padding) * height;
    info_header.xPixelsPerM = 0;
    info_header.yPixelsPerM = 0;
    info_header.colorsUsed = 0;
    info_header.colorsImportant = 0;

    file.write(reinterpret_cast<char*>(&file_header), sizeof(file_header));
    file.write(reinterpret_cast<char*>(&info_header), sizeof(info_header));

    for (int y = height - 1; y >= 0; --y) {
        for (int x = 0; x < width; ++x) {
            Pixel p = GetPixel(x, y);
            unsigned char r = static_cast<unsigned char>(p.r * MAX_COLOR);
            unsigned char g = static_cast<unsigned char>(p.g * MAX_COLOR);
            unsigned char b = static_cast<unsigned char>(p.b * MAX_COLOR);
            file.write(reinterpret_cast<char*>(&b), 1);
            file.write(reinterpret_cast<char*>(&g), 1);
            file.write(reinterpret_cast<char*>(&r), 1);
        }
        for (int i = 0; i < padding; i++) {
            file.put(0);
        }
    }
}