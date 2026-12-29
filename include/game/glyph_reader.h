#ifndef GAME_GLYPH_READER_H_
#define GAME_GLYPH_READER_H_

typedef struct {
    unsigned char *next;
    signed char bitsLeft;
    unsigned char current;
} GlyphBitReader;

#endif /* GAME_GLYPH_READER_H_ */
