#include "../game/card_tables.h"
#include "../game/ov002_mini_monster.h"
#include <nitro/mi.h>

extern int Card_GetMonsterVisualId(int value);
extern int Ov002_CompareMiniMonsterIds(const void *left, const void *right);
extern int Array_FindSorted(const void *key, const void *array, unsigned short count, int size,
    int (*compare)(const void *, const void *));

typedef unsigned short u16;

char *Ov002_FindMiniMonsterInfo(int cardId) {
    MiniMonster search;
    char *base = (char *)gMiniMonsterInfos.entries;
    int index;

    Fill32(0, &search, sizeof(search));
    search.id = (short)Card_GetMonsterVisualId(cardId);
    index = Array_FindSorted(&search, base, (u16)gMiniMonsterCount, sizeof(search),
            Ov002_CompareMiniMonsterIds);
    if (index >= 0 && (unsigned int)index < (unsigned int)gMiniMonsterCount) {
        return base + index * sizeof(search);
    }
    return 0;
}
