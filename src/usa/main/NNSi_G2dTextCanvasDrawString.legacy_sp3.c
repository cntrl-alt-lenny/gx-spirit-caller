#include "../game/font_drawing.h"
#include "../game/library_objects.h"

/* Draws one line of text. *end is where the next line starts, 0 after the last one. */
void NNSi_G2dTextCanvasDrawString(G2dTextCanvas *canvas, int x, int y, int colour,
    const char *text, const char **end) {
    int hSpace = canvas->hSpace;
    G2dFont *font = canvas->font;
    const char *pos = text;

    unsigned short (*getNextChar)(const char **) = font->next;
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
