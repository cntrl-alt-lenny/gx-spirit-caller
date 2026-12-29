#include "../game/card_properties.h"
#include "../game/card_data.h"

#include "../game/scene2d.h"

void Card_ClearNewMarks(void) {
    int index;
    int length = gCardTableLength;

    for (index = 0; index < length; index++) {
        gSave.cardMarks[index] &= ~(1 << CARD_MARK_NEW);
    }
}
