typedef unsigned int u32;
typedef struct { char pad[0xd0c]; int enabled; char pad2[0x78]; int state; } Control;
typedef struct { u32 low:2; u32 special:1; u32 busy:1; u32 rest:28; } Bits;
typedef struct { char pad[0x300]; Bits flags; } Flags;
typedef struct { char pad[0x808]; u32 count; int active; int next; int other; } Work;
typedef struct { char pad[8]; int mode; } Mode;
typedef struct { u32 a,b; } Entry;
extern Control data_ov002_022d008c;
extern Flags data_ov002_022cd888;
extern Work data_ov002_022ce870;
extern Entry data_ov002_022ce878[];
extern Mode data_ov002_022cd65c;
extern int func_ov002_0229c6e8(int arg);
extern int func_ov002_0229cc60(int a, int b, int c);
extern int func_ov002_021d4d20(void);
extern void func_ov002_021d4804(void);
extern void func_ov002_021b1490(int a, int b, void *c, int n);
extern void func_ov002_021b077c(int a);
int func_ov002_021d4e28(void) {
    u32 i;
    if (func_ov002_0229c6e8(0)) return 1;
    if (data_ov002_022d008c.enabled && data_ov002_022cd888.flags.special)
        return func_ov002_021d4d20();
    switch (data_ov002_022d008c.state) {
    case 0:
        if (data_ov002_022ce870.count == 0) return 0;
        func_ov002_0229cc60((int)&data_ov002_022ce870, (int)data_ov002_022ce878, 8);
        data_ov002_022ce870.count--;
        for (i = 0; i < data_ov002_022ce870.count; i++)
            func_ov002_0229cc60((int)&data_ov002_022ce878[i], (int)&data_ov002_022ce878[i+1], 8);
        data_ov002_022cd888.flags.busy = 1;
        data_ov002_022ce870.active = 1;
        if (data_ov002_022d008c.enabled) {
            func_ov002_021b1490(7, -1, &data_ov002_022ce870, 8);
            data_ov002_022cd888.flags.busy = 0;
        }
        data_ov002_022ce870.next = 0;
        data_ov002_022ce870.other = 0;
        data_ov002_022d008c.state++;
    case 1:
        func_ov002_021d4804();
        if (data_ov002_022ce870.active) return 1;
        data_ov002_022d008c.state++;
    case 2:
        if (!data_ov002_022cd888.flags.busy) return 1;
        data_ov002_022d008c.state = 0;
        if (data_ov002_022ce870.count) return 1;
        if (data_ov002_022cd65c.mode == 3 && data_ov002_022ce870.active == 0) {
            func_ov002_021b077c(0);
            return 1;
        }
        return 0;
    }
    return 0;
}
