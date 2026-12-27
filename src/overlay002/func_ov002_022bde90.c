#include <nitro/mi.h>

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 pad[17];
} SummonView;

extern SummonView data_020c8e84[];
extern u32 data_020c8e80;
extern u16 func_0202bcb0(int value);
extern int Array_FindSorted(void *key, void *base, u32 count, u32 size, void *compare);
extern int func_ov002_022bdf20(short *leftId, short *rightId);

SummonView *func_ov002_022bde90(int cardId) {
    SummonView *table = data_020c8e84;
    int index;
    SummonView search;

    Fill32(0, &search, sizeof(search));
    search.id = func_0202bcb0(cardId);
    index = Array_FindSorted(&search, table, (u16)data_020c8e80, sizeof(search),
            func_ov002_022bdf20);
    if (index >= 0 && (u32)index < data_020c8e80) {
        return &table[index];
    }
    return 0;
}
