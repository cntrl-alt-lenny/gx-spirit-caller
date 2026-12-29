#include "../game/card_text.h"

extern char gEmptyText[];

char *Card_GetKindName(int kind) {
    if (kind == 0) {
        return gEmptyText;
    }
    return DialogText_Get(kind + 550);
}
