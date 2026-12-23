typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 key;
    u16 pad[17];
} Rec;

extern Rec data_020c8da4[];
extern u32 data_020c8da0;
extern void Fill32(u32 v, void *dst, u32 n);
extern u16 func_0202bc5c(int a);
extern int func_02005994(void *key, void *table, u32 count, u32 stride, void *cmp);
extern int func_ov002_022bde10(void);

Rec *func_ov002_022bdd80(int a)
{
    Rec *tbl = data_020c8da4;
    int idx;
    Rec buf;

    Fill32(0, &buf, 0x24);
    buf.key = func_0202bc5c(a);
    idx = func_02005994(&buf, tbl, (u16)data_020c8da0, 0x24, func_ov002_022bde10);
    if (idx >= 0 && (u32)idx < data_020c8da0) {
        return &tbl[idx];
    }
    return 0;
}
