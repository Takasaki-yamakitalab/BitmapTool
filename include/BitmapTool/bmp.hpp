#ifndef BMP_HPP
#define BMP_HPP

#include <vector>
#include <string>

namespace bmp {
#pragma pack(push, 1)
struct BMPFileHeader {
    uint16_t bfType;
    uint32_t bfSize;
    uint16_t bfReserved1;
    uint16_t bfReserved2;
    uint32_t bfOffBits;
};
struct BMPInfoHeader {
    uint32_t biSize;
    int32_t biWidth;
    int32_t biHeight;
    uint16_t biPlanes;
    uint16_t biBitCount;
    uint32_t biCompression;
    uint32_t biSizeImage;
    int32_t biXPelsPerMeter;
    int32_t biYPelsPerMeter;
    uint32_t biClrUsed;
    uint32_t biClrImportant;
};
#pragma pack(pop)

struct Image1bit {
    int width;
    int height;
    std::vector<uint8_t> data;
};
struct Image32 {
    int width;
    int height;
    std::vector<uint32_t> data;
};
using Image = Image1bit;

struct Glyph {
    int width;
    int height;
    std::vector<std::vector<bool>> pixels;
};

struct Vec2 {
    int x;
    int y;
};

struct Rect {
    int x1;
    int y1;
    int x2;
    int y2;
};

#ifdef __ANDROID__
constexpr uint32_t DEFAULT_FORWARD_COLOR = 0xFFFFBF00;
#else
constexpr uint32_t DEFAULT_FORWARD_COLOR = 0xFF00BFFF;
#endif

constexpr uint32_t DEFAULT_BACKWARD_COLOR = 0x00000000;
constexpr int DEFAULT_BEZIER_DIV = 20;

// bmp.cpp
Image loadBMP1bit(const std::string& filename);
Image loadBMP1bit(const char* data, size_t size);
bool getPixel(const Image& img, int x, int y);
Glyph extractGlyph(const Image& img, int index, int glyphWidth, int glyphHeight);
Glyph extractGlyphHalf(const Image& img, int index, int glyphWidth, int glyphHeight);

void drawGlyph(uint32_t* framebuffer, int fbWidth, int fbHeight, int posX, int posY, const Glyph& g, int scale,
               uint32_t color = DEFAULT_FORWARD_COLOR);
void drawExtendGlyph(uint32_t* framebuffer, int fbWidth, int fbHeight, int posX, int posY, const Glyph& g, int dstWidth,
                     int dstHeight, uint32_t color = DEFAULT_FORWARD_COLOR);
void drawLine(uint32_t* framebuffer, int fbWidth, int fbHeight, int x1, int y1, int x2, int y2,
              uint32_t color = DEFAULT_FORWARD_COLOR);
void drawLine(uint32_t* framebuffer, int fbWidth, int fbHeight, int x1, int y1, int x2, int y2, int weight,
              uint32_t color = DEFAULT_FORWARD_COLOR);
void drawBezier2(uint32_t* framebuffer, int fbWidth, int fbHeight, int x1, int y1, int x2, int y2, int x3, int y3,
                 int weight = 1, uint32_t color = DEFAULT_FORWARD_COLOR, int div = DEFAULT_BEZIER_DIV);
void drawRectangle(uint32_t* framebuffer, int fbWidth, int fbHeight, int x1, int y1, int x2, int y2, bool fill,
                   uint32_t color = DEFAULT_FORWARD_COLOR);
void drawCircle(uint32_t* framebuffer, int fbWidth, int fbHeight, int x, int y, int r, bool fill,
                uint32_t color = DEFAULT_FORWARD_COLOR);
void drawImage(uint32_t* framebuffer, int fbWidth, int fbHeight, int x, int y, const uint32_t* img, int imgWidth,
               int imgHeight);

void drawGlyph(uint32_t* framebuffer, int fbWidth, int fbX1, int fbY1, int fbX2, int fbY2, int posX, int posY,
               const Glyph& g, int scale, uint32_t color = DEFAULT_FORWARD_COLOR);
void drawExtendGlyph(uint32_t* framebuffer, int fbWidth, int fbX1, int fbY1, int fbX2, int fbY2, int posX, int posY,
                     const Glyph& g, int dstWidth, int dstHeight, uint32_t color = DEFAULT_FORWARD_COLOR);
void drawLine(uint32_t* framebuffer, int fbWidth, int fbX1, int fbY1, int fbX2, int fbY2, int x1, int y1, int x2,
              int y2, uint32_t color = DEFAULT_FORWARD_COLOR);
void drawLine(uint32_t* framebuffer, int fbWidth, int fbX1, int fbY1, int fbX2, int fbY2, int x1, int y1, int x2,
              int y2, int weight, uint32_t color = DEFAULT_FORWARD_COLOR);
void drawBezier2(uint32_t* framebuffer, int fbWidth, int fbX1, int fbY1, int fbX2, int fbY2, int x1, int y1, int x2,
                 int y2, int x3, int y3, int weight = 1, uint32_t color = DEFAULT_FORWARD_COLOR,
                 int div = DEFAULT_BEZIER_DIV);
void drawRectangle(uint32_t* framebuffer, int fbWidth, int fbX1, int fbY1, int fbX2, int fbY2, int x1, int y1, int x2,
                   int y2, bool fill, uint32_t color = DEFAULT_FORWARD_COLOR);
void drawCircle(uint32_t* framebuffer, int fbWidth, int fbX1, int fbY1, int fbX2, int fbY2, int x, int y, int r,
                bool fill, uint32_t color = DEFAULT_FORWARD_COLOR);

void save32bitBMP(const std::string& fname, int width, int height, const uint32_t* framebuffer);

// bmp_letters.cpp
int loadLetterGlyph();
int loadLetterGlyph(const std::vector<Glyph>& glyphs, const std::vector<std::string>& names);
void drawLetter(uint32_t* frameBuffer, int fbWidth, int fbHeight, int x, int y, const char c, int scale = 1,
                uint32_t color = DEFAULT_FORWARD_COLOR);
void drawLetter(uint32_t* frameBuffer, int fbWidth, int fbHeight, int x, int y, const std::string& c, int scale = 1,
                uint32_t color = DEFAULT_FORWARD_COLOR);
void drawString(uint32_t* frameBuffer, int fbWidth, int fbHeight, int x, int y, const std::string& str, int scale = 1,
                uint32_t color = DEFAULT_FORWARD_COLOR);
void drawString(uint32_t* frameBuffer, int fbWidth, int fbHeight, int x, int y, const std::vector<std::string>& str,
                int scale = 1, uint32_t color = DEFAULT_FORWARD_COLOR);
void drawFormatString(uint32_t* frameBuffer, int fbWidth, int fbHeight, int x, int y, int scale, uint32_t color,
                      const char* format, ...);
void drawFormatString(uint32_t* frameBuffer, int fbWidth, int fbHeight, int x, int y, int scale, uint32_t color,
                      const char* format, va_list args);

// bmp_multibyte.cpp
Image32 loadBMP32bit(const std::string& path);
Image32 loadBMP32bit(const char* data, size_t size);

// bmp_interface.cpp
void drawGlyph(uint32_t* framebuffer, int fbWidth, int fbHeight, const Vec2& pos, const Glyph& g, int scale,
               uint32_t color = DEFAULT_FORWARD_COLOR);
void drawGlyph(uint32_t* framebuffer, int fbWidth, const Rect& rect, const Vec2& pos, const Glyph& g, int scale,
               uint32_t color = DEFAULT_FORWARD_COLOR);
void drawExtendGlyph(uint32_t* framebuffer, int fbWidth, int fbHeight, const Vec2& pos, const Glyph& g, int dstWidth,
                     int dstHeight, uint32_t color = DEFAULT_FORWARD_COLOR);
void drawExtendGlyph(uint32_t* framebuffer, int fbWidth, const Rect& rect, const Vec2& pos, const Glyph& g,
                     int dstWidth, int dstHeight, uint32_t color = DEFAULT_FORWARD_COLOR);
void drawLine(uint32_t* framebuffer, int fbWidth, int fbHeight, const Vec2& p1, const Vec2& p2, int weight = 1,
              uint32_t color = DEFAULT_FORWARD_COLOR);
void drawLine(uint32_t* framebuffer, int fbWidth, const Rect& rect, const Vec2& p1, const Vec2& p2, int weight = 1,
              uint32_t color = DEFAULT_FORWARD_COLOR);
void drawBezier2(uint32_t* framebuffer, int fbWidth, int fbHeight, const Vec2& p1, const Vec2& p2, const Vec2& p3,
                 int weight = 1, uint32_t color = DEFAULT_FORWARD_COLOR, int div = DEFAULT_BEZIER_DIV);
void drawBezier2(uint32_t* framebuffer, int fbWidth, const Rect& rect, const Vec2& p1, const Vec2& p2, const Vec2& p3,
                 int weight = 1, uint32_t color = DEFAULT_FORWARD_COLOR, int div = DEFAULT_BEZIER_DIV);
void drawRectangle(uint32_t* framebuffer, int fbWidth, int fbHeight, const Vec2& p1, const Vec2& p2, bool fill,
                   uint32_t color = DEFAULT_FORWARD_COLOR);
void drawRectangle(uint32_t* framebuffer, int fbWidth, const Rect& rect, const Vec2& p1, const Vec2& p2, bool fill,
                   uint32_t color = DEFAULT_FORWARD_COLOR);
void drawCircle(uint32_t* framebuffer, int fbWidth, int fbHeight, const Vec2& center, int r, bool fill,
                uint32_t color = DEFAULT_FORWARD_COLOR);
void drawCircle(uint32_t* framebuffer, int fbWidth, const Rect& rect, const Vec2& center, int r, bool fill,
                uint32_t color = DEFAULT_FORWARD_COLOR);
void drawImage(uint32_t* framebuffer, int fbWidth, int fbHeight, const Vec2& pos, const uint32_t* img, int imgWidth,
               int imgHeight);
void drawLetter(uint32_t* frameBuffer, int fbWidth, int fbHeight, const Vec2& pos, const char c, int scale = 1,
                uint32_t color = DEFAULT_FORWARD_COLOR);
void drawLetter(uint32_t* frameBuffer, int fbWidth, int fbHeight, const Vec2& pos, const std::string& c, int scale = 1,
                uint32_t color = DEFAULT_FORWARD_COLOR);
void drawString(uint32_t* frameBuffer, int fbWidth, int fbHeight, const Vec2& pos, const std::string& str, int scale = 1,
                uint32_t color = DEFAULT_FORWARD_COLOR);
void drawString(uint32_t* frameBuffer, int fbWidth, int fbHeight, const Vec2& pos, const std::vector<std::string>& str,
                int scale = 1, uint32_t color = DEFAULT_FORWARD_COLOR);
void drawFormatString(uint32_t* frameBuffer, int fbWidth, int fbHeight, const Vec2& pos, int scale, uint32_t color,
                      const char* format, ...);

}  // namespace bmp
#endif
