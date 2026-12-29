#include "../game/runtime_data.h"
#include "../game/card_text.h"

char *Card_GetKindName(int kind) {
    if (kind == 0) {
        return gEmptyText;
    }
    return DialogText_Get(kind + 550);
}
