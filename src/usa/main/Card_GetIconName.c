#include "../game/card_text.h"

extern char gEmptyText[];

char *Card_GetIconName(int icon) {
    if (icon == 0) {
        return gEmptyText;
    }
    return DialogText_Get(icon + 570);
}
