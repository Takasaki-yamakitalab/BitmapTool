#include <BitmapTool/bmp.hpp>
#include <fstream>
#include <sstream>

namespace bmp {

Image32 loadBMP32bit(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    Image32 img = {-1, -1, std::vector<uint32_t>(0)};
    if (!file) {
        fprintf(stderr, "[ERROR] Failed to open file `%s`.\n", filename.c_str());
        return img;
    }
    std::stringstream ss;
    ss << file.rdbuf();
    std::string data = ss.str();
    return loadBMP32bit(data.c_str(), data.size());
}

Image32 loadBMP32bit(const char* data, size_t size) {
    Image32 img = {-1, -1, std::vector<uint32_t>(0)};
    if (data == NULL) return img;
    BMPFileHeader fh;
    BMPInfoHeader ih;
    memcpy(&fh, data, sizeof(fh));
    memcpy(&ih, data + sizeof(fh), sizeof(ih));
    if (fh.bfType != 0x4D42) {
        return img;
    }
    if (ih.biBitConunt != 1) {
        return img;
    }
    img.width = ih.biWidth;
    img.height = std::abs(ih.biHeight);
    // size_t rowSize = ((img.width + 31) / 32) * 4;
    size_t rowSize = img.width;
    img.data.resize(rowSize * img.height);

    bool isBottomUp = (ih.biHeight > 0);
    for (int y = 0; y < img.height; y++) {
        int i = isBottomUp ? (img.height - 1 - y) : y;
        memcpy(img.data.data() + i * rowSize, data + fh.bfOffBits + y * rowSize, rowSize);
    }
    return img;
}
}
