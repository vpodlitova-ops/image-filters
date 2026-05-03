#include "parser.h"

#include <sstream>
#include <stdexcept>

ParserOutput Parser::Parse(int argc, char** argv) {
    ParserOutput path;
    if (argc < 3) {
        throw std::runtime_error("Недостаточно аргументов");
    }
    path.input = argv[1];
    path.output = argv[2];
    int i = 3;
    while (i < argc) {
        std::string current = argv[i];
        if (current == "-gs") {
            path.filters.push_back(std::make_unique<GrayscaleFilter>());
            i += 1;
        } else if (current == "-neg") {
            path.filters.push_back(std::make_unique<NegativeFilter>());
            i += 1;
        } else if (current == "-crop") {
            if (i + 2 >= argc) {
                throw std::runtime_error("Фильтр crop требует 2 аргумента");
            }
            int x = std::stoi(argv[i + 1]);
            int y = std::stoi(argv[i + 2]);
            path.filters.push_back(std::make_unique<CropFilter>(x, y));
            i += 3;
        } else if (current == "-sharp") {
            path.filters.push_back(std::make_unique<SharpeningFilter>());
            i += 1;
        } else if (current == "-edge") {
            if (i + 1 >= argc) {
                throw std::runtime_error("Фильтр edge требует аргумент");
            }
            double t = std::stod(argv[i + 1]);
            path.filters.push_back(std::make_unique<EdgeFilter>(t));
            i += 2;
        } else if (current == "-blur") {
            if (i + 1 >= argc) {
                throw std::runtime_error("Фильтр blur требует сигму");
            }
            double sigma = std::stod(argv[i + 1]);
            if (sigma <= 0) {
                throw std::runtime_error("Sigma должна быть больше 0");
            }
            path.filters.push_back(std::make_unique<BlurFilter>(sigma));
            i += 2;
        } else if (current == "-wave") {
            if (i + 3 >= argc) {
                throw std::runtime_error("Фильтр wave требует 3 аргумента");
            }
            double a = std::stod(argv[i + 1]);
            double f = std::stod(argv[i + 2]);
            std::string dir = argv[i + 3];
            if (dir != "x" && dir != "y" && dir != "xy") {
                throw std::runtime_error("Такое направление фильтр не поддерживает. ИЗВИНИТЕ");
            }
            path.filters.push_back(std::make_unique<WaveFilter>(a, f, dir));
            i += 4;
        } else {
            throw std::runtime_error("Такого фильтра нет");
        }
    }
    return path;
}