#include "../game/text.h"

void Text_StartTyping(TextState *text, char *string, char *tiles, int x, int y, int size,
    TextDraw draw) {
    text->rest = string;
    text->startX = x;
    text->y = y;
    text->startY = y;
    text->tiles = tiles;
    text->size = size;
    text->draw = draw;
}
