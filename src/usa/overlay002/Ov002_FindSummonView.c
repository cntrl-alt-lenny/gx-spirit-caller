#include "../game/system_values.h"

#include "../game/ov002_summon_view.h"
#include <nitro/mi.h>

typedef unsigned short u16;
typedef unsigned int u32;

extern SummonView gSummonViews[];
extern int Card_GetMonsterVisualId(int value);
extern int Array_FindSorted(const void *key, const void *array, unsigned short count, int size,
    int (*compare)(const void *, const void *));
extern int Ov002_CompareSummonViewIds(const void *left, const void *right);

SummonView *Ov002_FindSummonView(int cardId) {
    SummonView *table = gSummonViews;
    int index;
    SummonView search;

    Fill32(0, &search, sizeof(search));
    search.id = Card_GetMonsterVisualId(cardId);
    index = Array_FindSorted(&search, table, (u16)gSummonViewCount, sizeof(search),
            Ov002_CompareSummonViewIds);
    if (index >= 0 && (u32)index < gSummonViewCount) {
        return &table[index];
    }
    return 0;
}
