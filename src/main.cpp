
#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include "scene.h"
#include "raytracer.h"

void writeImage(int w, int h, const std::vector<Color3> &pxVals, const std::string &filename) {
    std::ofstream outFile(filename, std::ios::binary);
    if (!outFile.is_open()) {
        throw FileIOException("Could not open output file: " + filename);
    }
    outFile << "P6\n";
    outFile << w << " " << h << "\n";
    outFile << "255\n";
    for (int i = 0; i < pxVals.size(); i++) {
        uint8_t r = static_cast<uint8_t>(pxVals[i].r());
        uint8_t g = static_cast<uint8_t>(pxVals[i].g());
        uint8_t b = static_cast<uint8_t>(pxVals[i].b());
        outFile.write(reinterpret_cast<const char *>(&r), 1);
        outFile.write(reinterpret_cast<const char *>(&g), 1);
        outFile.write(reinterpret_cast<const char *>(&b), 1);
    }
}

int main(int argc, char **argv) {
    if (argc != 4 || std::string(argv[2]) != "-o") {
        std::cerr << "Usage is: raytracer <filename> -o <image_out>\n";
        return 1;
    }

    try {
        std::ifstream file(argv[1]);
        if (!file.is_open()) {
            throw FileIOException(std::string("Could not open input file: ") + argv[1]);
        }
        Scene scene = Scene::parseSceneJson(file);
        RayTracer rt = RayTracer(scene);
        std::vector<Color3> pxVals = rt.render();
        const Camera &cam = scene.getCameras()[0];
        writeImage(cam.res_h, cam.res_v, pxVals, argv[3]);
    } catch (const RayTracerException &e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    } catch (const std::exception &e) {
        std::cerr << "Unexpected error: " << e.what() << "\n";
        return 1;
    }
}
