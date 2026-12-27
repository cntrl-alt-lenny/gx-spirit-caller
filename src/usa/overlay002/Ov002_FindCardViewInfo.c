#include <nitro/mi.h>

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 pad[11];
} CardView;

extern CardView data_020c95b4[];
extern u32 data_020c95b0;
extern u16 func_0202bc5c(int value);
extern int Array_FindSorted(void *key, void *base, u32 count, u32 size, void *compare);
extern int Ov002_CompareCardViewIds(short *leftId, short *rightId);

CardView *Ov002_FindCardViewInfo(int cardId) {
    CardView *table = data_020c95b4;
    int index;
    CardView search;

    Fill32(0, &search, sizeof(search));
    search.id = func_0202bc5c(cardId);
    index = Array_FindSorted(&search, table, (u16)data_020c95b0, sizeof(search),
            Ov002_CompareCardViewIds);
    if (index >= 0 && (u32)index < data_020c95b0) {
        return &table[index];
    }
    return 0;
}
