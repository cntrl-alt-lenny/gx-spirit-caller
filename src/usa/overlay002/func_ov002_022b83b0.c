typedef struct { unsigned short side:1, slot:5, index:8, rest:2; } Card;
typedef union { Card b; unsigned short raw; } CardValue;
extern char data_ov002_022d1830[];
extern char data_ov002_022d1330[];
extern short data_ov002_022ccbcc[][3];
int func_ov002_022b83b0(void *p, int *x, int *y)
{
    CardValue c;
    int kind;
    char *base = data_ov002_022d1330;
    c.raw = *(unsigned short *)(data_ov002_022d1830 + 0x90);
    if (c.b.slot == 11) {
        kind = (c.b.index - *(int *)(base + c.b.side * 0xcc + 0x488)) % 3;
    } else {
        kind = data_ov002_022ccbcc[c.b.slot][0];
    }
    switch (kind) {
    case 0: default: *x = 0x17000; *y = 0; break;
    case 1: *x = 0x16000; *y = 0x1500; break;
    case 2: *x = 0x15000; *y = 0xeb00; break;
    }
    return 1;
}

