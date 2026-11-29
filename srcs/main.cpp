#include "App.hpp"
#include "mesh/ObjParser.hpp"

#include <iostream>
#include <utility>

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "usage: " << (argc > 0 ? argv[0] : "scop") << " <model.obj>\n";
        return 1;
    }

    try {
        // Parse first: a bad .obj fails here, before any window/GL is created.
        scop::Mesh mesh = scop::ObjParser::loadFromFile(argv[1]);
        scop::App app(argv[1], std::move(mesh));
        app.run();
    } catch (const std::exception& e) {
        std::cerr << "scop: error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
