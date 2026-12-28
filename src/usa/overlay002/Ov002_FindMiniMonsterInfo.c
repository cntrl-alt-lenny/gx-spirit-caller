#include "../game/card_tables.h"
#include <nitro/mi.h>

extern int Card_GetMonsterVisualId(int value);
extern int Ov002_CompareMiniMonsterIds(const void *left, const void *right);
extern int Array_FindSorted(const void *key, const void *array, unsigned short count, int size,
    int (*compare)(const void *, const void *));
extern char gMiniMonsterInfos[];

typedef unsigned short u16;

typedef struct {
    u16 visualId;
    u16 pad2[3];
} SearchEntry;

char *Ov002_FindMiniMonsterInfo(int cardId) {
    SearchEntry search;
    char *base = gMiniMonsterInfos;
    int index;

    Fill32(0, &search, sizeof(search));
    search.visualId = (u16)Card_GetMonsterVisualId(cardId);
    index = Array_FindSorted(&search, base, (u16)gMiniMonsterCount, sizeof(search),
            Ov002_CompareMiniMonsterIds);
    if (index >= 0 && (unsigned int)index < (unsigned int)gMiniMonsterCount) {
        return base + index * sizeof(search);
    }
    return 0;
}
