typedef struct { unsigned short side:1, slot:5, index:8, rest:2; } Card;
typedef union { Card b; unsigned short raw; } CardValue;
typedef struct { int key, val, pad; } Ent;
typedef struct { char pad0[0x14]; int n; Ent ents[1]; } Obj;
typedef struct Obj02025880 Obj02025880;
extern char data_ov002_022d1830[];
extern char data_ov002_022d1330[];
extern short data_ov002_022ccbcc[][3];
extern int func_0202160c(Obj *o, int key, int idx);
/* The thunk is declared void in its C file, but this caller consumes r0. */
extern int func_02021668(void *p, int index);
extern int func_0202582c(Obj02025880 *arg0);
int func_ov002_022b848c(Obj **p)
{
    CardValue c;
    int kind;
    int obj;
    char *base = data_ov002_022d1330;
    c.raw = *(unsigned short *)(data_ov002_022d1830 + 0x90);
    if (c.b.slot == 11) {
        kind = (c.b.index - *(int *)(base + c.b.side * 0xcc + 0x488)) % 3;
    } else {
        kind = data_ov002_022ccbcc[c.b.slot][0];
    }
    obj = func_0202160c(*p, 3, kind + 0x2e);
    if (func_0202582c((Obj02025880 *)func_0202160c(*p, 3, kind + 0x2e)) || (func_02021668((void *)obj, 0) & 0x100)) return 1;
    return 0;
}
