#include "../game/runtime_data.h"
#include "../game/card_text.h"

char *Card_GetAttributeName(int attribute) {
    if (attribute == 0) {
        return gEmptyText;
    }
    return DialogText_Get(attribute + 530);
}
