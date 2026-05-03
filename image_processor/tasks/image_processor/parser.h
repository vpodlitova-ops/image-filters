#pragma once

#include <string>
#include <vector>
#include <memory>

#include "filters.h"

struct ParserOutput {
    std::string input;
    std::string output;
    std::vector<std::unique_ptr<FilterBase>> filters;
};

class Parser {
public:
    static ParserOutput Parse(int argc, char** argv);
};