#include "../game/card_text.h"
#include "../game/card_data.h"

/* The original compares the attribute as a signed value. */
int Card_IsMonster(int id) {
    if (id != 0 && (int)Card_GetAttribute(id) < 8) {
        return 1;
    }
    return 0;
}
