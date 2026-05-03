#include "filters.h"
#include <algorithm>
#include <cmath>

void CropFilter::Run(Image& image) const {
    int width = std::min(x_, image.GetWidth());
    int height = std::min(y_, image.GetHeight());
    Image result(width, height);
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            result.SetPixel(x, y, image.GetPixel(x, y));
        }
    }
    image = result;
}

void GrayscaleFilter::Run(Image& image) const {
    const double gray_r = 0.299;
    const double gray_g = 0.587;
    const double gray_b = 0.114;
    for (int y = 0; y < image.GetHeight(); ++y) {
        for (int x = 0; x < image.GetWidth(); ++x) {
            Pixel p = image.GetPixel(x, y);
            double gray = gray_r * p.r + gray_g * p.g + gray_b * p.b;
            image.SetPixel(x, y, Pixel(gray, gray, gray));
        }
    }
}

void NegativeFilter::Run(Image& image) const {
    for (int y = 0; y < image.GetHeight(); ++y) {
        for (int x = 0; x < image.GetWidth(); ++x) {
            Pixel p = image.GetPixel(x, y);
            double new_r = 1.0 - p.r;
            double new_g = 1.0 - p.g;
            double new_b = 1.0 - p.b;
            image.SetPixel(x, y, Pixel(new_r, new_g, new_b));
        }
    }
}

void SharpeningFilter::Run(Image& image) const {
    Image copy = image;
    const int sharp_const = 5;
    for (int y = 0; y < image.GetHeight(); ++y) {
        for (int x = 0; x < image.GetWidth(); ++x) {
            Pixel midle = copy.GetPixel(x, y);
            Pixel up = copy.GetPixel(x, y - 1);
            Pixel down = copy.GetPixel(x, y + 1);
            Pixel left = copy.GetPixel(x - 1, y);
            Pixel right = copy.GetPixel(x + 1, y);
            double r = sharp_const * midle.r - up.r - down.r - left.r - right.r;
            double g = sharp_const * midle.g - up.g - down.g - left.g - right.g;
            double b = sharp_const * midle.b - up.b - down.b - left.b - right.b;
            if (r < 0) {
                r = 0;
            } else if (r > 1) {
                r = 1;
            }
            if (g < 0) {
                g = 0;
            } else if (g > 1) {
                g = 1;
            }
            if (b < 0) {
                b = 0;
            } else if (b > 1) {
                b = 1;
            }
            image.SetPixel(x, y, Pixel(r, g, b));
        }
    }
}

void EdgeFilter::Run(Image& image) const {
    const int edge_const = 4;
    GrayscaleFilter gs;
    gs.Run(image);
    Image copy = image;
    for (int y = 0; y < image.GetHeight(); y++) {
        for (int x = 0; x < image.GetWidth(); x++) {
            Pixel midle = copy.GetPixel(x, y);
            Pixel up = copy.GetPixel(x, y - 1);
            Pixel down = copy.GetPixel(x, y + 1);
            Pixel left = copy.GetPixel(x - 1, y);
            Pixel right = copy.GetPixel(x + 1, y);
            double value = edge_const * midle.r - up.r - down.r - left.r - right.r;
            if (value > threshold_) {
                image.SetPixel(x, y, Pixel(1, 1, 1));
            } else {
                image.SetPixel(x, y, Pixel(0, 0, 0));
            }
        }
    }
}

void BlurFilter::Run(Image& image) const {
    int width = image.GetWidth();
    int height = image.GetHeight();
    int radius = static_cast<int>(sigma_ * 3);
    std::vector<double> kernel(2 * radius + 1);
    double sum = 0;
    for (int i = -radius; i <= radius; ++i) {
        double value = std::exp(-(i * i) / (2 * sigma_ * sigma_));
        kernel[i + radius] = value;
        sum += value;
    }
    for (double& v : kernel) {
        v /= sum;
    }
    Image temp(width, height);
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            double r = 0;
            double g = 0;
            double b = 0;
            for (int k = -radius; k <= radius; ++k) {
                int nx = x + k;
                if (nx < 0) {
                    nx = 0;
                } else if (nx >= width) {
                    nx = width - 1;
                }
                Pixel p = image.GetPixel(nx, y);
                double w = kernel[k + radius];
                r += p.r * w;
                g += p.g * w;
                b += p.b * w;
            }
            temp.SetPixel(x, y, Pixel(r, g, b));
        }
    }
    Image result(width, height);
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            double r = 0;
            double g = 0;
            double b = 0;
            for (int k = -radius; k <= radius; ++k) {
                int ny = y + k;
                if (ny < 0) {
                    ny = 0;
                } else if (ny >= height) {
                    ny = height - 1;
                }
                Pixel p = temp.GetPixel(x, ny);
                double w = kernel[k + radius];
                r += p.r * w;
                g += p.g * w;
                b += p.b * w;
            }
            result.SetPixel(x, y, Pixel(r, g, b));
        }
    }
    image = result;
}

void WaveFilter::Run(Image& image) const {
    int width = image.GetWidth();
    int height = image.GetHeight();
    Image copy = image;
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            int new_x = x;
            int new_y = y;
            if (direction_ == "x") {
                new_x = x + static_cast<int>(amplitude_ * std::sin(y * frequency_));
            } else if (direction_ == "y") {
                new_y = y + static_cast<int>(amplitude_ * std::sin(x * frequency_));
            } else if (direction_ == "xy") {
                new_x = x + static_cast<int>(amplitude_ * std::sin(y * frequency_));
                new_y = y + static_cast<int>(amplitude_ * std::sin(x * frequency_));
            }
            if (new_x < 0) {
                new_x = 0;
            } else if (new_x >= width) {
                new_x = width - 1;
            }
            if (new_y < 0) {
                new_y = 0;
            } else if (new_y >= height) {
                new_y = height - 1;
            }
            image.SetPixel(x, y, copy.GetPixel(new_x, new_y));
        }
    }
}