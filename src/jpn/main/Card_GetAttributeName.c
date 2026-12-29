#include "../game/card_text.h"

extern char gEmptyText[];

char *Card_GetAttributeName(int attribute) {
    if (attribute == 0) {
        return gEmptyText;
    }
    return DialogText_Get(attribute + 530);
}
