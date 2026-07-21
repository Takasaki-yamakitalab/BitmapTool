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
    if (size < sizeof(BMPFileHeader) + sizeof(BMPInfoHeader)) return img;

    BMPFileHeader fh;
    BMPInfoHeader ih;
    memcpy(&fh, data, sizeof(fh));
    memcpy(&ih, data + sizeof(fh), sizeof(ih));
    if (fh.bfType != 0x4D42) return img;
    if (ih.biBitCount != 32) return img;

    img.width = ih.biWidth;
    img.height = std::abs(ih.biHeight);

    size_t rowSize = img.width * 4;
    img.data.resize(img.width * img.height);

    if (size < fh.bfOffBits + (rowSize * img.height)) return img;

    bool isBottomUp = (ih.biHeight > 0);
    for (int y = 0; y < img.height; y++) {
        int i = isBottomUp ? (img.height - 1 - y) : y;
        memcpy(img.data.data() + i * img.width, data + fh.bfOffBits + y * rowSize, rowSize);
    }
    return img;
}
}  // namespace bmp
