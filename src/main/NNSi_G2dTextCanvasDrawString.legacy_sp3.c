#include "game/library_objects.h"

/* A G2dFont with the function that reads its strings. */
typedef struct {
    G2dFontInfo *info;
    unsigned short (*getNextChar)(const char **pos); /* gives the next character, steps over it */
} FontWithReader;

extern int NNS_G2dCharCanvasDrawChar(void *charCanvas, void *font, int x, int y, int colour,
    unsigned short key);

/* Draws one line of text. *end is where the next line starts, 0 after the last one. */
void NNSi_G2dTextCanvasDrawString(G2dTextCanvas *canvas, int x, int y, int colour,
    const char *text, const char **end) {
    int hSpace = canvas->hSpace;
    FontWithReader *font = (FontWithReader *)canvas->font;
    const char *pos = text;

    unsigned short (*getNextChar)(const char **) = font->getNextChar;
    unsigned short character = getNextChar(&pos);
    while (character != 0) {
        if (character == '\n') {
            break;
        }
        x += NNS_G2dCharCanvasDrawChar(canvas->charCanvas, font, x, y, colour, character);
        x += hSpace;
        character = getNextChar(&pos);
    }
    if (end != 0) {
        *end = (character == '\n') ? pos : 0;
    }
}
