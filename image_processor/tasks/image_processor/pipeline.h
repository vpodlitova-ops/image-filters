#pragma once

#include <vector>
#include <memory>
#include "filters.h"

class Pipeline {
private:
    std::vector<std::unique_ptr<FilterBase>> filters_;

public:
    explicit Pipeline(std::vector<std::unique_ptr<FilterBase>> f);
    void Run(Image& image);
};