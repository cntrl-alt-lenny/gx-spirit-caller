extern unsigned char data_ov002_022ce870[];
extern unsigned char data_ov002_022cf08c[];
typedef struct { unsigned char pad[0xce8]; int counter; } Counters;
extern Counters data_ov002_022d008c;
extern void func_ov002_021c9aa0(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_0229acd0(int a, int b, int c, int d);
typedef struct { unsigned int id:13; unsigned int rest:19; unsigned short serial; unsigned char pad[14]; } Slot;
void func_ov002_021cd56c(void) {
    int f = (*(unsigned short *)data_ov002_022ce870 & 0x8000) ? 1 : 0;
    int i = (unsigned char)*(unsigned short *)(data_ov002_022ce870 + 2);
    Slot *p = (Slot *)(data_ov002_022cf08c + (f & 1) * 0x868 + 0x30) + i;
    if (p->id != 0) {
        p->serial = ++data_ov002_022d008c.counter;
        func_ov002_021c9aa0(f, i, 1, 0);
        func_ov002_0229acd0(0x24, 0, 0, 0);
    }
    *(int *)(data_ov002_022ce870 + 0x80c) = 0;
}

