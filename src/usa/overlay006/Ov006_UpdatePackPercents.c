#include "../game/ov006_core.h"

#define FIRST_PERCENT_SPRITE 8
enum { PICTURE_DIGITS = 13, PICTURE_PERCENT = 23, PICTURE_LOW = 24 };

/* How many percent of each pack the player has: three digits and the sign. Below 50 percent of all
 * cards there is one other picture. */
int Ov006_UpdatePackPercents(PackPage *page) {
    ListPlace *place = &page->places[page->place];
    int i;
    int index;
    int offset;
    int y;
    int isPack;
    int percent;
    void *object;
    int flags;
    int j;
    int key;
    int picture;
    int x;
    int extraX;

    for (i = 0, offset = 0, y = 30; i < PACK_ROWS; i++, offset += 4, y += PACK_ROW_HEIGHT) {
        int hundreds;
        int tens;
        int ones;

        index = place->first + i;
        isPack = index >= 0 && index < place->count;
        percent = isPack ? page->rows[index].perMille / 10 : 0;
        j = 0;
        x = 190;
        hundreds = percent % 1000 / 100;
        tens = percent % 100 / 10;
        ones = percent % 10;
        for (; j < 4; x += 6, j++) {
            key = j + offset;
            object = Script_FindObject(page->list, OBJECT_SPRITE, key + FIRST_PERCENT_SPRITE);
            if (isPack) {
                flags = 0x1c1;
                switch (j) {
                case 0:
                    picture = hundreds + PICTURE_DIGITS;
                    if (percent < 100) {
                        flags = 0;
                    }
                    break;
                case 1:
                    picture = tens + PICTURE_DIGITS;
                    if (percent < 10) {
                        flags = 0;
                    }
                    break;
                case 2:
                    picture = ones + PICTURE_DIGITS;
                    break;
                default:
                    picture = PICTURE_PERCENT;
                    break;
                }
                if (index == 0 && percent < 50) {
                    switch (j) {
                    case 0:
                        flags = 0;
                        break;
                    case 1:
                        flags = 0;
                        break;
                    case 2:
                        picture = PICTURE_LOW;
                        break;
                    }
                }
            } else {
                flags = 0;
                picture = flags;
            }
            extraX = j == 3 ? 2 : 0;
            ScriptObject_SetValue(object, VALUE_PICTURE, key + FIRST_PERCENT_SPRITE);
            ScriptObject_SetValue(object, VALUE_X, x + extraX);
            ScriptObject_SetValue(object, VALUE_Y, y);
            ScriptObject_SetValue(object, VALUE_PRIORITY, 3);
            ScriptObject_SetValue(object, VALUE_ORDER, 0);
            ScriptObject_SetValue(object, VALUE_SET, 0);
            ScriptObject_SetValue(object, VALUE_SPRITE, picture);
            ScriptObject_SetValue(object, VALUE_FLAGS, flags);
        }
    }
    return 1;
}
