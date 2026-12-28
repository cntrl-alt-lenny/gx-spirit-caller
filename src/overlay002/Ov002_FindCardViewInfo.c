#include <nitro/mi.h>

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 pad[11];
} CardView;

extern CardView gCardModels[];
extern u32 gCardModelCount;
extern int Card_GetMonsterVisualId(int value);
extern int Array_FindSorted(const void *key, const void *array, unsigned short count, int size,
    int (*compare)(const void *, const void *));
extern int Ov002_CompareCardViewIds(const void *left, const void *right);

CardView *Ov002_FindCardViewInfo(int cardId) {
    CardView *table = gCardModels;
    int index;
    CardView search;

    Fill32(0, &search, sizeof(search));
    search.id = Card_GetMonsterVisualId(cardId);
    index = Array_FindSorted(&search, table, (u16)gCardModelCount, sizeof(search),
            Ov002_CompareCardViewIds);
    if (index >= 0 && (u32)index < gCardModelCount) {
        return &table[index];
    }
    return 0;
}
