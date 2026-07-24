#include "../include/BitmapTool/bmp.hpp"

int main(void) {
    bmp::loadLetterGlyph();
    std::vector<uint32_t> dst(300 * 400, 0);
    bmp::drawString(dst.data(), 400, 300, 10, 10, "0123456789");
    bmp::drawString(dst.data(), 400, 300, 10, 50, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdef");
    bmp::drawString(dst.data(), 400, 300, 10, 100, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz");
    bmp::drawString(dst.data(), 400, 300, 10, 200, "ABCDEFGHIJKLMNOPQRSTUVWXYZ\nabcdefghijklmnopqrstuvwxyz");
    bmp::save32bitBMP("result.bmp", 400, 300, dst.data());
    bmp::Image32 img32 = bmp::loadBMP32bit("result.bmp");
    bmp::save32bitBMP("result_2.bmp", img32.width, img32.height, img32.data.data());
    return 0;
}
