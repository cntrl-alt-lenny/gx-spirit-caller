#include <nitro/mi.h>

#include "../game/card_monster.h"
extern int Array_FindSorted(const void *key, const void *array, unsigned short count, int size,
    int (*compare)(const void *, const void *));
extern int Ov002_CompareCardViewIds(const void *left, const void *right);

CardMonster *Ov002_FindCardViewInfo(int cardId) {
    CardMonster *table = gCardModels.entries;
    int index;
    CardMonster search;

    Fill32(0, &search, sizeof(search));
    search.id = Card_GetMonsterVisualId(cardId);
    index = Array_FindSorted(&search, table, (u16)gCardModelCount, sizeof(search),
            Ov002_CompareCardViewIds);
    if (index >= 0 && (u32)index < gCardModelCount) {
        return &table[index];
    }
    return 0;
}
