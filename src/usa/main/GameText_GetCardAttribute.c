#include "../game/runtime_data.h"
#include "../game/card_text.h"

char *GameText_GetCardAttribute(int id) {
    if (id == 0) {
        return gEmptyText;
    }
    return GameText_Get(id + 0x212);
}
