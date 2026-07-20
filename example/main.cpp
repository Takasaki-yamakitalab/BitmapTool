#include "../include/BitmapTool/bmp.hpp"

int main(void) {
    bmp::Image img = bmp::loadBMP1bit("dot_font_x11y23.bmp");
    std::vector<bmp::Glyph> glyphs;
    for (int i = 0; i < 32 * 5; i++) {
        glyphs.push_back(bmp::extractGlyph(img, i, 11, 23));
    }
    std::vector<std::string> names = {
        "0",       "1",     "2",     "3",     "4",       "5",       "6",      "7",        "8",     "9",
        "_",       "^",     "+",     "-",     "times",   "div",     "=",      "%",        ";",     ":",
        "<",       ">",     "<=",    ">=",    ":=",      "=:",      "deg",    "'",        "\"",    "|",
        "||",      "infty", "A",     "B",     "C",       "D",       "E",      "F",        "G",     "H",
        "I",       "J",     "K",     "L",     "M",       "N",       "O",      "P",        "Q",     "R",
        "S",       "T",     "U",     "V",     "W",       "X",       "Y",      "Z",        "a",     "b",
        "c",       "d",     "e",     "f",     "g",       "h",       "i",      "j",        "k",     "l",
        "m",       "n",     "o",     "p",     "q",       "r",       "s",      "t",        "u",     "v",
        "w",       "x",     "y",     "z",     "!",       ",",       ".",      "?",        "(",     ")",
        "{",       "}",     "[",     "]",     "/",       "\\",      "Alpha",  "Beta",     "Gamma", "Delta",
        "Epsilon", "Zeta",  "Eta",   "Theta", "Iota",    "Kappa",   "Lambda", "Mu",       "Nu",    "Xi",
        "Omicron", "Pi",    "Rho",   "Sigma", "Tau",     "Upsilon", "Phi",    "Chi",      "Psi",   "Omega",
        "alpha",   "beta",  "gamma", "delta", "epsilon", "zeta",    "eta",    "theta",    "iota",  "kappa",
        "lambda",  "mu",    "nu",    "xi",    "omicron", "pi",      "rho",    "sigma",    "tau",   "upsilon",
        "phi",     "chi",   "psi",   "omega", "sqrt",    "(",       ")",      "integral", " "};
    bmp::loadLetterGlyph(glyphs, names);
    std::vector<uint32_t> dst(300 * 400, 0);
    bmp::drawString(dst.data(), 400, 300, 10, 10, "0123456789");
    bmp::drawString(dst.data(), 400, 300, 10, 50, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdef");
    bmp::drawString(dst.data(), 400, 300, 10, 100, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz");
    bmp::drawString(dst.data(), 400, 300, 10, 200, "ABCDEFGHIJKLMNOPQRSTUVWXYZ\nabcdefghijklmnopqrstuvwxyz");
    bmp::save32bitBMP("result.bmp", 400, 300, dst.data());
    // bmp::Image32 img32 = bmp::loadBMP32bit("result.bmp");
    // bmp::save32bitBMP("result_2.bmp", img32.width, img32.height, img32.data.data());
    return 0;
}
