#include "../game/card_tables.h"

#include <nitro/mi.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef struct {
    u16 key, base;
    u8 count, pad;
    u8 flags[6];
} Entry;

typedef struct {
    Entry *entries;
} Table;

extern int MonsterPicture_CompareIds(const void *left, const void *right);
extern int Array_FindSorted(const void *key, const void *array, unsigned short count, int size,
    int (*compare)(const void *, const void *));
extern struct {
    int pad[2];
    Table *table;
} gCardData;

int MonsterPicture_Find(const char *path) {
    Entry key;
    int cardId, index;
    Entry *entry;
    int flags, part, i, found;

    cardId = (path[9] - '0') * 1000 + (path[10] - '0') * 100 + (path[11] - '0') * 10 +
        (path[12] - '0');
    Fill32(0, &key, 12);
    key.key = cardId;
    index = Array_FindSorted(&key, gCardData.table->entries, (u16)gMiniMonsterCount, 12, MonsterPicture_CompareIds);
    entry = &gCardData.table->entries[index];
    if (index < 0) {
        return 0;
    }
    flags = 0;
    if (path[14] == 'a') {
        part = 0;
    } else {
        part = 1;
    }
    flags |= part << 6;
    if (path[15] == 'f') {
        part = 0;
    } else if (path[15] == 'b') {
        part = 1;
    } else {
        part = 2;
    }
    flags |= part << 4;
    if (path[16] == '0') {
        part = 0;
    } else if (path[16] == '1') {
        part = 1;
    } else if (path[16] == '2') {
        part = 2;
    } else if (path[16] == '3') {
        part = 3;
    } else {
        part = 4;
    }
    flags |= part << 1;
    flags |= path[17] == 'd' ? 1 : 0;
    found = 0;
    for (i = 0; i < entry->count; i++) {
        if (flags == entry->flags[i]) {
            found = i;
            break;
        }
    }
    return entry->base + found;
}
