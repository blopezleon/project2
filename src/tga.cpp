#include "tga.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>

TGAImage::TGAImage(int width, int height, int bpp, unsigned char imageDescriptor) {
    if (width < 1 || height < 1 || bpp < 1) {
        std::cerr << "Invalid dimensions" << std::endl;
        return;
    }

    header.idLength = 0;
    header.colorMapType = 0;
    header.dataTypeCode = 2;
    header.colorMapOrigin = 0;
    header.colorMapLength = 0;
    header.colorMapDepth = 0;
    header.xOrigin = 0;
    header.yOrigin = 0;
    header.width = width;
    header.height = height;
    header.bitsPerPixel = 24;
    header.imageDescriptor = imageDescriptor;

    size_t pixelCount = header.width * header.height;
    size_t bytesPerPixel = header.bitsPerPixel / 8;
    size_t totalBytes = pixelCount * bytesPerPixel;

    pixelData.clear();
    pixelData.resize(totalBytes, 0);
}

bool TGAImage::read(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file) {
        std::cerr << "Error opening file: " << filename << std::endl;
        return false;
    }

    file.read(reinterpret_cast<char*>(&header), sizeof(TGAHeader));
    if (header.dataTypeCode != 2) {
        std::cerr << "Unsupported TGA format" << std::endl;
        return false;
    }

    if (header.width < 1 || header.height < 1 || header.bitsPerPixel < 1) {
        std::cerr << "Invalid image dimensions" << std::endl;
        return false;
    }

    size_t pixelCount = header.width * header.height;
    size_t bytesPerPixel = header.bitsPerPixel / 8;
    size_t totalBytes = pixelCount * bytesPerPixel;

    pixelData.clear();
    pixelData.resize(totalBytes);

    file.read(reinterpret_cast<char*>(pixelData.data()), totalBytes);

    if (file.gcount() != totalBytes) {
        std::cerr << "Error: Failed to read all pixel data" << std::endl;
        return false;
    }

    return true;
}

bool TGAImage::write(const std::string& filename, unsigned char imageDescriptor) const {
    std::ofstream file(filename, std::ios::binary);
    if (!file) {
        std::cerr << "Error opening file for writing: " << filename << std::endl;
        return false;
    }

    TGAHeader writeHeader;
    writeHeader.idLength = 0;
    writeHeader.colorMapType = 0;
    writeHeader.dataTypeCode = 2;
    writeHeader.colorMapOrigin = 0;
    writeHeader.colorMapLength = 0;
    writeHeader.colorMapDepth = 0;
    writeHeader.xOrigin = 0;
    writeHeader.yOrigin = 0;
    writeHeader.width = header.width;
    writeHeader.height = header.height;
    writeHeader.bitsPerPixel = 24;
    

    writeHeader.imageDescriptor = imageDescriptor;

    file.write(reinterpret_cast<const char*>(&writeHeader), sizeof(TGAHeader));

    size_t pixelCount = writeHeader.width * writeHeader.height;
    size_t bytesPerPixel = writeHeader.bitsPerPixel / 8;
    size_t totalBytes = pixelCount * bytesPerPixel;

    if (pixelData.size() != totalBytes) {
        std::cerr << "Error: Invalid pixel data size" << std::endl;
        return false;
    }

    file.write(reinterpret_cast<const char*>(pixelData.data()), totalBytes);

    if (!file) {
        std::cerr << "Error: Failed to write all pixel data" << std::endl;
        return false;
    }

    return true;
}

unsigned char TGAImage::addChannels(unsigned char top, unsigned char bottom) {
    return clamp(static_cast<int>(top) + static_cast<int>(bottom));
}

unsigned char TGAImage::subtractChannels(unsigned char top, unsigned char bottom) {
    return clamp(static_cast<int>(top) - static_cast<int>(bottom));
}

unsigned char TGAImage::multiplyChannels(unsigned char top, unsigned char bottom) {
    float topNorm = normalize(top);
    float bottomNorm = normalize(bottom);
    return denormalize(topNorm * bottomNorm);
}

unsigned char TGAImage::screenChannels(unsigned char top, unsigned char bottom) {
    return denormalize(1.0f - (1.0f - normalize(top)) * (1.0f - normalize(bottom)));
}

unsigned char TGAImage::overlayChannels(unsigned char top, unsigned char bottom) {
    float topNorm = normalize(top);
    float bottomNorm = normalize(bottom);
    float result;
    
    if (bottomNorm <= 0.5f) {
        result = 2.0f * topNorm * bottomNorm;
    } else {
        result = 1.0f - 2.0f * (1.0f - topNorm) * (1.0f - bottomNorm);
    }
    
    return denormalize(result);
}

unsigned char TGAImage::clamp(int value) {
    if (value < 0) return 0;
    if (value > 255) return 255;
    return static_cast<unsigned char>(value);
}

float TGAImage::normalize(unsigned char value) {
    return static_cast<float>(value) / 255.0f;
}

unsigned char TGAImage::denormalize(float value) {
    return static_cast<unsigned char>(std::round(value * 255.0f));
}

void TGAImage::multiply(const TGAImage& topLayer) {
    for (size_t i = 0; i < pixelData.size(); i += 3) {
        pixelData[i + 2] = multiplyChannels(pixelData[i + 2], topLayer.pixelData[i + 2]); // Red
        pixelData[i + 1] = multiplyChannels(pixelData[i + 1], topLayer.pixelData[i + 1]); // Green
        pixelData[i] = multiplyChannels(pixelData[i], topLayer.pixelData[i]);             // Blue
    }
}

void TGAImage::screen(const TGAImage& bottomLayer) {
    for (size_t i = 0; i < pixelData.size(); i += 3) {
        pixelData[i + 2] = screenChannels(pixelData[i + 2], bottomLayer.pixelData[i + 2]); // Red
        pixelData[i + 1] = screenChannels(pixelData[i + 1], bottomLayer.pixelData[i + 1]); // Green
        pixelData[i] = screenChannels(pixelData[i], bottomLayer.pixelData[i]);             // Blue
    }
}

void TGAImage::subtract(const TGAImage& bottomLayer) {
    for (size_t i = 0; i < pixelData.size(); i += 3) {
        pixelData[i + 2] = subtractChannels(pixelData[i + 2], bottomLayer.pixelData[i + 2]); // Red
        pixelData[i + 1] = subtractChannels(pixelData[i + 1], bottomLayer.pixelData[i + 1]); // Green
        pixelData[i] = subtractChannels(pixelData[i], bottomLayer.pixelData[i]);             // Blue
    }
}

void TGAImage::overlay(const TGAImage& bottomLayer) {
    for (size_t i = 0; i < pixelData.size(); i += 3) {
        pixelData[i + 2] = overlayChannels(pixelData[i + 2], bottomLayer.pixelData[i + 2]); // Red
        pixelData[i + 1] = overlayChannels(pixelData[i + 1], bottomLayer.pixelData[i + 1]); // Green
        pixelData[i] = overlayChannels(pixelData[i], bottomLayer.pixelData[i]);             // Blue
    }
}

void TGAImage::add(const TGAImage& topLayer, int red, int green, int blue) {
    for (size_t i = 0; i < pixelData.size(); i += 3) {
        pixelData[i] = clamp(static_cast<int>(pixelData[i]) + blue);    
        pixelData[i + 1] = clamp(static_cast<int>(pixelData[i + 1]) + green); 
        pixelData[i + 2] = clamp(static_cast<int>(pixelData[i + 2]) + red);  
    }
}

void TGAImage::scale(const TGAImage& topLayer, int red, int green, int blue) {
    for (size_t i = 0; i < pixelData.size(); i += 3) {
        pixelData[i] = clamp(static_cast<int>(pixelData[i]) * blue);    
        pixelData[i + 1] = clamp(static_cast<int>(pixelData[i + 1]) * green); 
        pixelData[i + 2] = clamp(static_cast<int>(pixelData[i + 2]) * red);   
    }
}

void TGAImage::addRedChannel(int value) {
    for (size_t i = 2; i < pixelData.size(); i += 3) {
        pixelData[i] = clamp(static_cast<int>(pixelData[i]) + value);
    }
}

void TGAImage::addGreenChannel(int value) {
    for (size_t i = 1; i < pixelData.size(); i += 3) {
        pixelData[i] = clamp(static_cast<int>(pixelData[i]) + value);
    }
}

void TGAImage::addBlueChannel(int value) {
    for (size_t i = 0; i < pixelData.size(); i += 3) {
        pixelData[i] = clamp(static_cast<int>(pixelData[i]) + value);
    }
}

void TGAImage::scaleChannels(float redScale, float greenScale, float blueScale) {
    for (size_t i = 0; i < pixelData.size(); i += 3) {
        pixelData[i] = clamp(static_cast<int>(pixelData[i] * blueScale));    
        pixelData[i + 1] = clamp(static_cast<int>(pixelData[i + 1] * greenScale));
        pixelData[i + 2] = clamp(static_cast<int>(pixelData[i + 2] * redScale));   
    }
}

void TGAImage::splitChannels(const std::string& outputPrefix) {
    TGAImage red(header.width, header.height, header.bitsPerPixel, header.imageDescriptor);
    TGAImage green(header.width, header.height, header.bitsPerPixel, header.imageDescriptor);
    TGAImage blue(header.width, header.height, header.bitsPerPixel, header.imageDescriptor);

    for (size_t i = 0; i < pixelData.size(); i += 3) {
        red.pixelData[i] = pixelData[i + 2];
        red.pixelData[i + 1] = pixelData[i + 2];
        red.pixelData[i + 2] = pixelData[i + 2];

        green.pixelData[i] = pixelData[i + 1];
        green.pixelData[i + 1] = pixelData[i + 1];
        green.pixelData[i + 2] = pixelData[i + 1];

        blue.pixelData[i] = pixelData[i];
        blue.pixelData[i + 1] = pixelData[i];
        blue.pixelData[i + 2] = pixelData[i];
    }

    red.write(outputPrefix + "_r.tga", header.imageDescriptor);
    green.write(outputPrefix + "_g.tga", header.imageDescriptor);
    blue.write(outputPrefix + "_b.tga", header.imageDescriptor);
}

bool TGAImage::combineChannels(const std::string& redFile, const std::string& greenFile, const std::string& blueFile) {
    TGAImage red, green, blue;
    if (!red.read(redFile) || !green.read(greenFile) || !blue.read(blueFile)) {
        return false;
    }

    if (red.header.width != green.header.width || red.header.width != blue.header.width ||
        red.header.height != green.header.height || red.header.height != blue.header.height) {
        return false;
    }

    header.width = red.header.width;
    header.height = red.header.height;
    size_t pixelCount = header.width * header.height;
    size_t bytesPerPixel = header.bitsPerPixel / 8;
    size_t totalBytes = pixelCount * bytesPerPixel;
    pixelData.resize(totalBytes);

    for (size_t i = 0; i < pixelData.size(); i += 3) {
        pixelData[i] = blue.pixelData[i];
        pixelData[i + 1] = green.pixelData[i];
        pixelData[i + 2] = red.pixelData[i];
    }

    return true;
}

void TGAImage::rotate180() {
    size_t width = header.width;
    size_t height = header.height;
    std::vector<unsigned char> rotated(pixelData.size());

    for (size_t y = 0; y < height; y++) {
        for (size_t x = 0; x < width; x++) {
            size_t srcIndex = (y * width + x) * 3;
            size_t dstIndex = ((height - 1 - y) * width + (width - 1 - x)) * 3;
            rotated[dstIndex] = pixelData[srcIndex];
            rotated[dstIndex + 1] = pixelData[srcIndex + 1];
            rotated[dstIndex + 2] = pixelData[srcIndex + 2];
        }
    }

    pixelData = std::move(rotated);
}

void TGAImage::setPixel(size_t index, unsigned char blue, unsigned char green, unsigned char red) {
    if (index * 3 + 2 >= pixelData.size()) {
        return;
    }
    pixelData[index * 3] = blue;
    pixelData[index * 3 + 1] = green;
    pixelData[index * 3 + 2] = red;
}

bool TGAImage::hasSameDimensions(const TGAImage& other) const {
    return header.width == other.header.width && 
           header.height == other.header.height &&
           pixelData.size() == other.pixelData.size();
}

