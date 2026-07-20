#include <BitmapTool/bmp.hpp>
#include <stdarg.h>
#include <stdio.h>

namespace bmp {
static std::vector<Glyph> sg_glyphs;
static std::vector<std::string> sg_names;

int loadLetterGlyph(const std::vector<Glyph>& glyphs, const std::vector<std::string>& names) {
    sg_glyphs = glyphs;
    sg_names = names;
    return 0;
}

void drawLetter(uint32_t* frameBuffer, int fbWidth, int fbHeight, int x, int y, const char c, int scale, uint32_t color) {
    for (int i = 0; i < sg_names.size(); i++) {
        if (sg_names[i] == std::string(1, c)) {
            drawGlyph(frameBuffer, fbWidth, fbHeight, x, y, sg_glyphs[i], scale, color);
        }
    }
}
void drawLetter(uint32_t* frameBuffer, int fbWidth, int fbHeight, int x, int y, const std::string& c, int scale, uint32_t color) {
    for (int i = 0; i < sg_names.size(); i++) {
        if (sg_names[i] == c) {
            drawGlyph(frameBuffer, fbWidth, fbHeight, x, y, sg_glyphs[i], scale, color);
        }
    }
}

void drawString(uint32_t* frameBuffer, int fbWidth, int fbHeight, int x, int y, const std::string& str, int scale, uint32_t color) {
    for (auto& c : str) {
        for (int i = 0; i < sg_names.size(); i++) {
            if (sg_names[i] == std::string(1, c)) {
                drawGlyph(frameBuffer, fbWidth, fbHeight, x, y, sg_glyphs[i], scale, color);
                x += sg_glyphs[i].width * scale;
            }
        }
    }
}
void drawString(uint32_t* frameBuffer, int fbWidth, int fbHeight, int x, int y, const std::vector<std::string>& str, int scale, uint32_t color) {
    for (auto& c : str) {
        for (int i = 0; i < sg_names.size(); i++) {
            if (sg_names[i] == c) {
                drawGlyph(frameBuffer, fbWidth, fbHeight, x, y, sg_glyphs[i], scale, color);
                x += sg_glyphs[i].width * scale;
            }
        }
    }
}

void drawFormatString(uint32_t* framebuffer, int fbWidth, int fbHeight, int x, int y, int scale, uint32_t color, const char* format, ...) {
    char buffer[256];
    va_list ap;
    va_start(ap, format);
#ifdef __ANDROID__
    vsprintf(buffer, format, ap);
#else
    vsprintf_s(buffer, sizeof(buffer), format, ap);
#endif
    drawString(framebuffer, fbWidth, fbHeight, x, y, buffer, scale, color);
}
}
