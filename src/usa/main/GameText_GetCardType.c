#include "../game/runtime_data.h"
#include "../game/card_text.h"

char *GameText_GetCardType(int id) {
    if (id == 0) {
        return gEmptyText;
    }
    return GameText_Get(id + 0x1f4);
}
