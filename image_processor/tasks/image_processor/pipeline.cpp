#include "pipeline.h"

Pipeline::Pipeline(std::vector<std::unique_ptr<FilterBase>> f) : filters_(std::move(f)) {
}

void Pipeline::Run(Image& image) {
    for (auto& filter : filters_) {
        filter->Run(image);
    }
}