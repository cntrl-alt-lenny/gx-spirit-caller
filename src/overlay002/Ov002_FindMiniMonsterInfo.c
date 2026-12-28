/* Array_FindSorted requires a generic comparison callback. */
#include <nitro/mi.h>

extern int Card_GetMonsterVisualId(int value);
extern int Ov002_CompareMiniMonsterIds(const void *left, const void *right);
extern int Array_FindSorted(const void *key, const void *array, unsigned short count, int size,
    int (*compare)(const void *, const void *));
extern int gMiniMonsterCount[];
extern char gMiniMonsterInfos[];

typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 pad2[3];
} SearchEntry;

char *Ov002_FindMiniMonsterInfo(int cardId) {
    SearchEntry search;
    char *base = gMiniMonsterInfos;
    int index;

    Fill32(0, &search, sizeof(search));
    search.id = (u16)Card_GetMonsterVisualId(cardId);
    index = Array_FindSorted(&search, base, (u16)gMiniMonsterCount[0], sizeof(search),
            Ov002_CompareMiniMonsterIds);
    if (index >= 0 && (unsigned int)index < (unsigned int)gMiniMonsterCount[0]) {
        return base + index * sizeof(search);
    }
    return 0;
}
