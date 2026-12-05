/*
 * Built-in 5x7 bitmap font (no external font file, no texture upload).
 */
#ifndef BI_FONT_H
#define BI_FONT_H

#include <tamtypes.h>

#define BI_FONT_GLYPH_W 5
#define BI_FONT_GLYPH_H 7

/* Glyph rows for a character; unknown characters render as a space. */
const unsigned char *bi_font_glyph(char c);

/* Width in pixels of a string at the given integer scale. */
int bi_font_text_width(const char *text, int scale);

#endif /* BI_FONT_H */
