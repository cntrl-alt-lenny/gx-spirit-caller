#include "game/card_data.h"
#include "game/card_tables.h"
#include "game/types.h"

#include <nitro/mi.h>

extern int MonsterPicture_CompareIds(const void *left, const void *right);
extern int Array_FindSorted(const void *key, const void *array, unsigned short count, int size,
    int (*compare)(const void *, const void *));

/* The row of a monster picture, 0 when the card has none. The path has the card number at
 * [9..12], then 'a' or not at [14], 'f', 'b' or other at [15], a digit 0 to 3 at [16] and 'd' or
 * not at [17]; these make the variant byte (bits 6, 5-4, 3-1, 0) looked for in entry->variants.
 * An unknown variant gives the card's first row. */
int MonsterPicture_Find(const char *path) {
    MonsterPictureEntry key;
    int cardId, index;
    MonsterPictureEntry *entry;
    int variant, field, i, found;

    cardId = (path[9] - '0') * 1000 + (path[10] - '0') * 100 + (path[11] - '0') * 10 +
        (path[12] - '0');
    Fill32(0, &key, sizeof(key));
    key.number = cardId;
    index = Array_FindSorted(&key, gCardData.pictures->entries, (u16)gMiniMonsterCount,
        sizeof(MonsterPictureEntry), MonsterPicture_CompareIds);
    entry = &gCardData.pictures->entries[index];
    if (index < 0) {
        return 0;
    }
    variant = 0;
    if (path[14] == 'a') {
        field = 0;
    } else {
        field = 1;
    }
    variant |= field << 6;
    if (path[15] == 'f') {
        field = 0;
    } else if (path[15] == 'b') {
        field = 1;
    } else {
        field = 2;
    }
    variant |= field << 4;
    if (path[16] == '0') {
        field = 0;
    } else if (path[16] == '1') {
        field = 1;
    } else if (path[16] == '2') {
        field = 2;
    } else if (path[16] == '3') {
        field = 3;
    } else {
        field = 4;
    }
    variant |= field << 1;
    variant |= path[17] == 'd' ? 1 : 0;
    found = 0;
    for (i = 0; i < entry->count; i++) {
        if (variant == entry->variants[i]) {
            found = i;
            break;
        }
    }
    return entry->first + found;
}
