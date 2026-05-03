#pragma once
#include "image.h"

class FilterBase {
public:
    virtual ~FilterBase() = default;
    virtual void Run(Image& image) const = 0;
};

class CropFilter : public FilterBase {
private:
    int x_;
    int y_;

public:
    CropFilter(int x, int y) : x_(x), y_(y) {
    }

    void Run(Image& image) const override;
};

class GrayscaleFilter : public FilterBase {
public:
    void Run(Image& image) const override;
};

class NegativeFilter : public FilterBase {
public:
    void Run(Image& image) const override;
};

class SharpeningFilter : public FilterBase {
public:
    void Run(Image& image) const override;
};

class EdgeFilter : public FilterBase {
private:
    double threshold_;

public:
    explicit EdgeFilter(double t) : threshold_(t) {
    }

    void Run(Image& image) const override;
};

class BlurFilter : public FilterBase {
private:
    double sigma_;

public:
    explicit BlurFilter(double sigma) : sigma_(sigma) {
    }

    void Run(Image& image) const override;
};

class WaveFilter : public FilterBase {
private:
    double amplitude_;
    double frequency_;
    std::string direction_;

public:
    WaveFilter(double a, double f, const std::string& dir) : amplitude_(a), frequency_(f), direction_(dir) {
    }

    void Run(Image& image) const override;
};