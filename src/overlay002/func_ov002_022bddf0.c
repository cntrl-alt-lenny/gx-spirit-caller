#include <nitro/mi.h>

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 key;
    u16 pad[11];
} Rec;

extern Rec data_020c9694[];
extern u32 data_020c9690;
extern u16 func_0202bcb0(int a);
extern int Array_FindSorted(void *key, void *table, u32 count, u32 stride, void *cmp);
extern int func_ov002_022bde80(short *a, short *b);

Rec *func_ov002_022bddf0(int a)
{
    Rec *tbl = data_020c9694;
    int idx;
    Rec buf;

    Fill32(0, &buf, 0x18);
    buf.key = func_0202bcb0(a);
    idx = Array_FindSorted(&buf, tbl, (u16)data_020c9690, 0x18, func_ov002_022bde80);
    if (idx >= 0 && (u32)idx < data_020c9690) {
        return &tbl[idx];
    }
    return 0;
}
