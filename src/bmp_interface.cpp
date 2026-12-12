#include "BitmapTool/bmp.hpp"
#include <stdarg.h>

namespace bmp {

void drawGlyph(uint32_t* framebuffer, int fbWidth, int fbHeight, const Vec2& pos, const Glyph& g, int scale,
               uint32_t color) {
    drawGlyph(framebuffer, fbWidth, fbHeight, pos.x, pos.y, g, scale, color);
}
void drawGlyph(uint32_t* framebuffer, int fbWidth, const Rect& rect, const Vec2& pos, const Glyph& g, int scale,
               uint32_t color) {
    drawGlyph(framebuffer, fbWidth, rect.x1, rect.y1, rect.x2, rect.y2, pos.x, pos.y, g, scale, color);
}
void drawExtendGlyph(uint32_t* framebuffer, int fbWidth, int fbHeight, const Vec2& pos, const Glyph& g, int dstWidth,
                     int dstHeight, uint32_t color) {
    drawExtendGlyph(framebuffer, fbWidth, fbHeight, pos.x, pos.y, g, dstWidth, dstHeight, color);
}
void drawExtendGlyph(uint32_t* framebuffer, int fbWidth, const Rect& rect, const Vec2& pos, const Glyph& g,
                     int dstWidth, int dstHeight, uint32_t color) {
    drawExtendGlyph(framebuffer, fbWidth, rect.x1, rect.y1, rect.x2, rect.y2, pos.x, pos.y, g, dstWidth, dstHeight,
                    color);
}
void drawLine(uint32_t* framebuffer, int fbWidth, int fbHeight, const Vec2& p1, const Vec2& p2, int weight,
              uint32_t color) {
    drawLine(framebuffer, fbWidth, fbHeight, p1.x, p1.y, p2.x, p2.y, weight, color);
}
void drawLine(uint32_t* framebuffer, int fbWidth, const Rect& rect, const Vec2& p1, const Vec2& p2, int weight,
              uint32_t color) {
    drawLine(framebuffer, fbWidth, rect.x1, rect.y1, rect.x2, rect.y2, p1.x, p1.y, p2.x, p2.y, weight, color);
}
void drawBezier2(uint32_t* framebuffer, int fbWidth, int fbHeight, const Vec2& p1, const Vec2& p2, const Vec2& p3,
                 int weight, uint32_t color, int div) {
    drawBezier2(framebuffer, fbWidth, fbHeight, p1.x, p1.y, p2.x, p2.y, p3.x, p3.y, weight, color, div);
}
void drawBezier2(uint32_t* framebuffer, int fbWidth, const Rect& rect, const Vec2& p1, const Vec2& p2, const Vec2& p3,
                 int weight, uint32_t color, int div) {
    drawBezier2(framebuffer, fbWidth, rect.x1, rect.y1, rect.x2, rect.y2, p1.x, p1.y, p2.x, p2.y, p3.x, p3.y, weight,
                color, div);
}
void drawRectangle(uint32_t* framebuffer, int fbWidth, int fbHeight, const Vec2& p1, const Vec2& p2, bool fill,
                   uint32_t color) {
    drawRectangle(framebuffer, fbWidth, fbHeight, p1.x, p1.y, p2.x, p2.y, fill, color);
}
void drawRectangle(uint32_t* framebuffer, int fbWidth, const Rect& rect, const Vec2& p1, const Vec2& p2, bool fill,
                   uint32_t color) {
    drawRectangle(framebuffer, fbWidth, rect.x1, rect.y1, rect.x2, rect.y2, p1.x, p1.y, p2.x, p2.y, fill, color);
}
void drawCircle(uint32_t* framebuffer, int fbWidth, int fbHeight, const Vec2& center, int r, bool fill,
                uint32_t color) {
    drawCircle(framebuffer, fbWidth, fbHeight, center.x, center.y, r, fill, color);
}
void drawCircle(uint32_t* framebuffer, int fbWidth, const Rect& rect, const Vec2& center, int r, bool fill,
                uint32_t color) {
    drawCircle(framebuffer, fbWidth, rect.x1, rect.y1, rect.x2, rect.y2, center.x, center.y, r, fill, color);
}
void drawImage(uint32_t* framebuffer, int fbWidth, int fbHeight, const Vec2& pos, const uint32_t* img, int imgWidth,
               int imgHeight) {
    drawImage(framebuffer, fbWidth, fbHeight, pos.x, pos.y, img, imgWidth, imgHeight);
}
void drawLetter(uint32_t* frameBuffer, int fbWidth, int fbHeight, const Vec2& pos, const char c, int scale,
                uint32_t color) {
    drawLetter(frameBuffer, fbWidth, fbHeight, pos.x, pos.y, c, scale, color);
}
void drawLetter(uint32_t* frameBuffer, int fbWidth, int fbHeight, const Vec2& pos, const std::string& c, int scale,
                uint32_t color) {
    drawLetter(frameBuffer, fbWidth, fbHeight, pos.x, pos.y, c, scale, color);
}
void drawString(uint32_t* frameBuffer, int fbWidth, int fbHeight, const Vec2& pos, const std::string& str, int scale,
                uint32_t color) {
    drawString(frameBuffer, fbWidth, fbHeight, pos.x, pos.y, str, scale, color);
}
void drawString(uint32_t* frameBuffer, int fbWidth, int fbHeight, const Vec2& pos, const std::vector<std::string>& str,
                int scale, uint32_t color) {
    drawString(frameBuffer, fbWidth, fbHeight, pos.x, pos.y, str, scale, color);
}
void drawFormatString(uint32_t* frameBuffer, int fbWidth, int fbHeight, const Vec2& pos, int scale, uint32_t color,
                      const char* format, ...) {
    va_list ap;
    va_start(ap, format);
    drawFormatString(frameBuffer, fbWidth, fbHeight, pos.x, pos.y, scale, color, format, ap);
}

}  // namespace bmp
