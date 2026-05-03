#include "bmp.h"
#include "parser.h"
#include "pipeline.h"
#include <iostream>

int main(int argc, char** argv) {
    try {
        ParserOutput args = Parser::Parse(argc, argv);
        BMPImage image;
        image.Read(args.input);
        Pipeline pipeline(std::move(args.filters));
        pipeline.Run(image);
        image.Write(args.output);
        return 0;
    } catch (const std::exception& e) {
        std::cout << e.what() << '\n';
        return 1;
    }
}