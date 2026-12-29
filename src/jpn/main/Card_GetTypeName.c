#include "../game/card_text.h"

extern char gEmptyText[];

char *Card_GetTypeName(int type) {
    if (type == 0) {
        return gEmptyText;
    }
    return DialogText_Get(type + 500);
}
