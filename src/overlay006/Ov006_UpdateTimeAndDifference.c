#include "game/ov006_tables.h"

#define COLON 10                                /* the picture between minutes and seconds */

/* The clock, as minutes and seconds, and how many cards the deck has more or less than at the
 * start. */
int Ov006_UpdateTimeAndDifference(ListPage *page, int showTime, int showDifference) {
    CardStore *store = &gOv006_CardStore;
    void *sprite;
    int flags;
    int i;
    int x;
    ButtonSprite *part;
    int picture;
    int magnitude;
    int set;
    int y;
    int time;
    int digits[4];
    int difference;

    if (page->mode != PAGE_SIDE_EXCHANGE) {
        return 0;
    }
    time = Ov006_GetSecondsLeft(page);
    digits[0] = (time / 60) % 10;
    digits[1] = COLON;
    digits[2] = (time % 60) / 10;
    digits[3] = (time % 60) % 10;
    difference = store->amounts[LIST_DECK] - store->firstAmounts[LIST_DECK];
    magnitude = difference >= 0 ? difference : -difference;
    for (i = 0, part = gOv006_TimeSprites; i < 7; part++, i++) {
        if (i >= 0 && i <= 3) {
            if (showTime) {
                /* `if (!showTime)` gives other code. */
            } else {
                continue;
            }
        } else if (i >= 4 && i <= 6) {
            if (showDifference == 0) {
                continue;
            }
        }
        flags = 0x1c1;
        if (i >= 4 && i <= 6) {
            if (i == 4) {
                flags |= 2;
            }
            if (difference == 0) {
                flags = 0;
            } else if (magnitude < 10 && i == 5) {
                flags = 0;
            }
        }
        set = part->set;
        picture = part->picture;
        x = part->x;
        y = part->y;
        if (i >= 0 && i <= 3) {
            picture += digits[i];
            if (page->timed) {
                if (gSave.language != LANGUAGE_JAPANESE) {
                    x += 16;
                }
            } else {
                x += 256;
            }
        } else if (i == 4) {
            set = difference > 0 ? 2 : 1;
        } else if (i == 5) {
            picture += (magnitude % 100) / 10;
            x += magnitude >= 10 ? 4 : 0;
        } else if (i == 6) {
            picture += (magnitude % 10) % 10;
            x += magnitude >= 20 ? 4 : magnitude >= 10 ? 3 : 0;
        }
        sprite = Script_FindObject(page->script, OBJECT_SPRITE, i + LIST_SPRITE_FIRST_DIGIT);
        ScriptObject_SetValue(sprite, VALUE_PICTURE, i);
        ScriptObject_SetValue(sprite, VALUE_X, x);
        ScriptObject_SetValue(sprite, VALUE_Y, y);
        ScriptObject_SetValue(sprite, VALUE_PRIORITY, part->priority);
        ScriptObject_SetValue(sprite, VALUE_ORDER, part->order);
        ScriptObject_SetValue(sprite, VALUE_SET, set);
        ScriptObject_SetValue(sprite, VALUE_SPRITE, picture);
        ScriptObject_SetValue(sprite, VALUE_FLAGS, flags);
    }
    return 1;
}
