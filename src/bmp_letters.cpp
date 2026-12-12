#include <BitmapTool/bmp.hpp>
#include <map>
#include <stdarg.h>
#include <stdio.h>
#include <DotFont/dot_font.hpp>

namespace bmp {
static std::map<std::string, Glyph> sg_dict;

int loadLetterGlyph() {
    sg_dict.clear();
    Image img = loadBMP1bit((char*)dot_font::img, sizeof(dot_font::img));
    for (int i = 0; i < sizeof(dot_font::LETTERS)/sizeof(std::string); i++) {
        sg_dict[dot_font::LETTERS[i]] = bmp::extractGlyph(img, i, 11, 23);
    }
    return 0;
}
int loadLetterGlyph(const std::vector<Glyph>& glyphs, const std::vector<std::string>& names) {
    size_t size = std::min(glyphs.size(), names.size());
    for (size_t i = 0; i < size; i++) {
        sg_dict[names[i]] = glyphs[i];
    }
    return 0;
}

void drawLetter(uint32_t* frameBuffer, int fbWidth, int fbHeight, int x, int y, const char c, int scale, uint32_t color) {
    drawGlyph(frameBuffer, fbWidth, fbHeight, x, y, sg_dict[std::string(1, c)], scale, color);
}
void drawLetter(uint32_t* frameBuffer, int fbWidth, int fbHeight, int x, int y, const std::string& c, int scale, uint32_t color) {
    drawGlyph(frameBuffer, fbWidth, fbHeight, x, y, sg_dict[c], scale, color);
}

void drawString(uint32_t* frameBuffer, int fbWidth, int fbHeight, int x1, int y1, const std::string& str, int scale, uint32_t color) {
    int x = x1;
    int y = y1;
    for (auto& c : str) {
        if (c == '\n') {
            x = x1;
            y += sg_dict[" "].height;
            continue;
        }
        Glyph g = sg_dict[std::string(1, c)];
        if (x + g.width >= fbWidth) {
            x = x1;
            y += g.height;
        }
        drawGlyph(frameBuffer, fbWidth, fbHeight, x, y, g, scale, color);
        x += g.width;
    }
}
void drawString(uint32_t* frameBuffer, int fbWidth, int fbHeight, int x1, int y1, const std::vector<std::string>& str, int scale, uint32_t color) {
    int x = x1;
    int y = y1;
    for (auto& c : str) {
        if (c == "\n") {
            x = x1;
            y += sg_dict[" "].height;
            continue;
        }
        Glyph g = sg_dict[c];
        if (x + g.width >= fbWidth) {
            x = x1;
            y += g.height;
        }
        drawGlyph(frameBuffer, fbWidth, fbHeight, x, y, g, scale, color);
        x += g.width;
    }
}

void drawFormatString(uint32_t* frameBuffer, int fbWidth, int fbHeight, int x, int y, int scale, uint32_t color, const char* format, ...) {
    char buffer[256];
    va_list ap;
    va_start(ap, format);
#ifdef __ANDROID__
    vsprintf(buffer, format, ap);
#else
    vsprintf_s(buffer, sizeof(buffer), format, ap);
#endif
    drawString(frameBuffer, fbWidth, fbHeight, x, y, buffer, scale, color);
}
void drawFormatString(uint32_t* frameBuffer, int fbWidth, int fbHeight, int x, int y, int scale, uint32_t color,
                      const char* format, va_list ap) {
    char buffer[256];
#ifdef __ANDROID__
    vsprintf(buffer, format, ap);
#else
    vsprintf_s(buffer, sizeof(buffer), format, ap);
#endif
    drawString(frameBuffer, fbWidth, fbHeight, x, y, buffer, scale, color);
}
}
