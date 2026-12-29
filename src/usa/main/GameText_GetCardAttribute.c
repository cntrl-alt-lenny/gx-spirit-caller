#include "../game/card_text.h"

extern char gEmptyText[];

char *GameText_GetCardAttribute(int id) {
    if (id == 0) {
        return gEmptyText;
    }
    return GameText_Get(id + 0x212);
}
