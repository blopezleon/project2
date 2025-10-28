#ifndef TGA_H
#define TGA_H

#include <iostream>
#include <fstream>
#include <vector>

#pragma pack(push, 1)
struct TGAHeader {
    unsigned char idLength;
    unsigned char colorMapType;
    unsigned char dataTypeCode;
    unsigned short colorMapOrigin;
    unsigned short colorMapLength;
    unsigned char colorMapDepth;
    unsigned short xOrigin;
    unsigned short yOrigin;
    unsigned short width;
    unsigned short height;
    unsigned char bitsPerPixel;
    unsigned char imageDescriptor;  
};
#pragma pack(pop)

class TGAImage {
public:
    TGAImage(int width = 1, int height = 1, int bpp = 24, unsigned char imageDescriptor = 0);
    bool read(const std::string& filename);
    bool write(const std::string& filename, unsigned char imageDescriptor = 0) const;
    void multiply(const TGAImage& topLayer);
    void screen(const TGAImage& topLayer);
    void subtract(const TGAImage& topLayer);
    void overlay(const TGAImage& topLayer);
    void add(const TGAImage& topLayer, int red, int green, int blue);
    void scale(const TGAImage& topLayer, int red, int green, int blue);
    void addRedChannel(int value);
    void addGreenChannel(int value);
    void addBlueChannel(int value);
    void scaleChannels(float redScale, float greenScale, float blueScale);
    void splitChannels(const std::string& outputPrefix);
    bool combineChannels(const std::string& redFile, const std::string& greenFile, const std::string& blueFile);
    void rotate180();
    void setPixel(size_t index, unsigned char blue, unsigned char green, unsigned char red);
    bool hasSameDimensions(const TGAImage& other) const;

private:
    TGAHeader header;
    std::vector<unsigned char> pixelData;
    static unsigned char addChannels(unsigned char top, unsigned char bottom);
    static unsigned char subtractChannels(unsigned char top, unsigned char bottom);
    static unsigned char multiplyChannels(unsigned char top, unsigned char bottom);
    static unsigned char screenChannels(unsigned char top, unsigned char bottom);
    static unsigned char overlayChannels(unsigned char top, unsigned char bottom);
    static unsigned char clamp(int value);
    static float normalize(unsigned char value);
    static unsigned char denormalize(float value);
};

#endif 