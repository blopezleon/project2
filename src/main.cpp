#include "tga.h"
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

void printHelp() {
    std::cout << "Project 2: Image Processing, Fall 2023\n\nUsage:\n\t./project2.out [output] [firstImage] [method] [...]\n";
}

bool isValidTGAFile(const std::string& filename) {
    if (filename.length() < 4) return false;
    return filename.substr(filename.length() - 4) == ".tga";
}

bool fileExists(const std::string& filename) {
    std::ifstream file(filename);
    return file.good();
}

int main(int argc, char* argv[]) {
    if (argc == 1 || (argc == 2 && std::string(argv[1]) == "--help")) {
        printHelp();
        return 0;
    }

    if (!isValidTGAFile(argv[1])) {
        std::cout << "Invalid file name." << std::endl;
        return 1;
    }

    if (argc < 3) {
        std::cout << "Invalid file name." << std::endl;
        return 1;
    }

    if (!isValidTGAFile(argv[2])) {
        std::cout << "Invalid file name." << std::endl;
        return 1;
    }

    if (!fileExists(argv[2])) {
        std::cout << "File does not exist." << std::endl;
        return 1;
    }

    TGAImage trackingImage;
    if (!trackingImage.read(argv[2])) {
        std::cout << "Error reading input file." << std::endl;
        return 1;
    }


    unsigned char imageDescriptor = 0;

    bool needImageDescriptor32 = false;
    

    for (int i = 3; i < argc; i++) {
        std::string method = argv[i];
        if (method == "addred" || method == "addgreen" || method == "addblue" || 
            method == "combine" || method == "onlyred" || method == "onlygreen" || 
            method == "onlyblue" || method == "screen") {
            needImageDescriptor32 = true;
            break;
        }
    }

    for (int i = 3; i < argc; i++) {
        std::string method = argv[i];

        if (method == "multiply") {
            if (i + 1 >= argc) {
                std::cout << "Missing argument." << std::endl;
                return 1;
            }
            if (!isValidTGAFile(argv[i + 1])) {
                std::cout << "Invalid argument, invalid file name." << std::endl;
                return 1;
            }
            if (!fileExists(argv[i + 1])) {
                std::cout << "Invalid argument, file does not exist." << std::endl;
                return 1;
            }
            TGAImage secondImage;
            if (!secondImage.read(argv[i + 1])) {
                std::cout << "Error reading input file." << std::endl;
                return 1;
            }
            if (!trackingImage.hasSameDimensions(secondImage)) {
                std::cout << "Invalid argument, image dimensions do not match." << std::endl;
                return 1;
            }
            trackingImage.multiply(secondImage);
            i++;
        }
        else if (method == "subtract") {
            if (i + 1 >= argc) {
                std::cout << "Missing argument." << std::endl;
                return 1;
            }
            if (!isValidTGAFile(argv[i + 1])) {
                std::cout << "Invalid argument, invalid file name." << std::endl;
                return 1;
            }
            if (!fileExists(argv[i + 1])) {
                std::cout << "Invalid argument, file does not exist." << std::endl;
                return 1;
            }
            TGAImage secondImage;
            if (!secondImage.read(argv[i + 1])) {
                std::cout << "Error reading input file." << std::endl;
                return 1;
            }
            if (!trackingImage.hasSameDimensions(secondImage)) {
                std::cout << "Invalid argument, image dimensions do not match." << std::endl;
                return 1;
            }
            trackingImage.subtract(secondImage);
            i++;
        }
        else if (method == "overlay") {
            if (i + 1 >= argc) {
                std::cout << "Missing argument." << std::endl;
                return 1;
            }
            if (!isValidTGAFile(argv[i + 1])) {
                std::cout << "Invalid argument, invalid file name." << std::endl;
                return 1;
            }
            if (!fileExists(argv[i + 1])) {
                std::cout << "Invalid argument, file does not exist." << std::endl;
                return 1;
            }
            TGAImage secondImage;
            if (!secondImage.read(argv[i + 1])) {
                std::cout << "Error reading input file." << std::endl;
                return 1;
            }
            if (!trackingImage.hasSameDimensions(secondImage)) {
                std::cout << "Invalid argument, image dimensions do not match." << std::endl;
                return 1;
            }
            trackingImage.overlay(secondImage);
            i++;
        }
        else if (method == "screen") {
            if (i + 1 >= argc) {
                std::cout << "Missing argument." << std::endl;
                return 1;
            }
            if (!isValidTGAFile(argv[i + 1])) {
                std::cout << "Invalid argument, invalid file name." << std::endl;
                return 1;
            }
            if (!fileExists(argv[i + 1])) {
                std::cout << "Invalid argument, file does not exist." << std::endl;
                return 1;
            }
            TGAImage secondImage;
            if (!secondImage.read(argv[i + 1])) {
                std::cout << "Error reading input file." << std::endl;
                return 1;
            }
            if (!trackingImage.hasSameDimensions(secondImage)) {
                std::cout << "Invalid argument, image dimensions do not match." << std::endl;
                return 1;
            }
            trackingImage.screen(secondImage);
            i++;
        }
        else if (method == "combine") {
            if (i + 2 >= argc) {
                std::cout << "Missing argument." << std::endl;
                return 1;
            }
            if (!isValidTGAFile(argv[i + 1]) || !isValidTGAFile(argv[i + 2])) {
                std::cout << "Invalid argument, invalid file name." << std::endl;
                return 1;
            }
            if (!fileExists(argv[i + 1]) || !fileExists(argv[i + 2])) {
                std::cout << "Invalid argument, file does not exist." << std::endl;
                return 1;
            }
            if (!trackingImage.write("temp_combine_red.tga", imageDescriptor)) {
                std::cout << "Error combining channels." << std::endl;
                return 1;
            }
            if (!trackingImage.combineChannels("temp_combine_red.tga", argv[i + 1], argv[i + 2])) {
                std::cout << "Error combining channels." << std::endl;
                std::remove("temp_combine_red.tga");
                return 1;
            }
            std::remove("temp_combine_red.tga");
            i += 2;
        }
        else if (method == "flip") {
            trackingImage.rotate180();
        }
        else if (method == "onlyred") {
            trackingImage.splitChannels("temp");
            if (!trackingImage.read("temp_r.tga")) {
                std::cout << "Error processing red channel." << std::endl;
                return 1;
            }
            std::remove("temp_r.tga");
            std::remove("temp_g.tga");
            std::remove("temp_b.tga");
        }
        else if (method == "onlygreen") {
            trackingImage.splitChannels("temp");
            if (!trackingImage.read("temp_g.tga")) {
                std::cout << "Error processing green channel." << std::endl;
                return 1;
            }
            std::remove("temp_r.tga");
            std::remove("temp_g.tga");
            std::remove("temp_b.tga");
        }
        else if (method == "onlyblue") {
            trackingImage.splitChannels("temp");
            if (!trackingImage.read("temp_b.tga")) {
                std::cout << "Error processing blue channel." << std::endl;
                return 1;
            }
            std::remove("temp_r.tga");
            std::remove("temp_g.tga");
            std::remove("temp_b.tga");
        }
        else if (method == "addred" || method == "addgreen" || method == "addblue") {
            if (i + 1 >= argc) {
                std::cout << "Missing argument." << std::endl;
                return 1;
            }
            char* endptr;
            int value = std::strtol(argv[i + 1], &endptr, 10);
            if (*endptr != '\0') {
                std::cout << "Invalid argument, expected number." << std::endl;
                return 1;
            }
            if (method == "addred") trackingImage.addRedChannel(value);
            else if (method == "addgreen") trackingImage.addGreenChannel(value);
            else trackingImage.addBlueChannel(value);
            i++;
        }
        else if (method == "scalered" || method == "scalegreen" || method == "scaleblue") {
            if (i + 1 >= argc) {
                std::cout << "Missing argument." << std::endl;
                return 1;
            }
            char* endptr;
            float value = std::strtof(argv[i + 1], &endptr);
            if (*endptr != '\0') {
                std::cout << "Invalid argument, expected number." << std::endl;
                return 1;
            }
            if (method == "scalered") trackingImage.scaleChannels(value, 1.0f, 1.0f);
            else if (method == "scalegreen") trackingImage.scaleChannels(1.0f, value, 1.0f);
            else trackingImage.scaleChannels(1.0f, 1.0f, value);
            i++;
        }
        else {
            std::cout << "Invalid method name." << std::endl;
            return 1;
        }
    }

    if (needImageDescriptor32) {
        imageDescriptor = 32;
    }

    if (!trackingImage.write(argv[1], imageDescriptor)) {
        std::cout << "Error writing output file." << std::endl;
        return 1;
    }

    return 0;
}

