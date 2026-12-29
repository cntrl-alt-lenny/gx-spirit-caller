#include "../game/runtime_data.h"
#include "../game/card_text.h"

char *Card_GetTypeName(int type) {
    if (type == 0) {
        return gEmptyText;
    }
    return DialogText_Get(type + 500);
}
