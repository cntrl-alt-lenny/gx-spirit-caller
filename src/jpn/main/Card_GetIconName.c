#include "../game/runtime_data.h"
#include "../game/card_text.h"

char *Card_GetIconName(int icon) {
    if (icon == 0) {
        return gEmptyText;
    }
    return DialogText_Get(icon + 570);
}
