extern void *DwcMatch_GetWork(void);
extern void DwcMatch_SetState(int state);
extern int func_0204b0d0(int a0);
extern void func_0204bb5c(int id, int kind);
extern void func_0204c40c(int action);
#define BYTE(p,o) (((unsigned char *)(p))[o])
#define WORD(p,o) (*(int *)((char *)(p) + (o)))
#define HALF(p,o) (*(unsigned short *)((char *)(p) + (o)))
struct Context { unsigned char pad[0xf4]; int slots[32]; unsigned char pad174[0x15c]; unsigned char ids[32]; };
void func_0204fe54(int a, int mode, unsigned char *data) {
    int index;
    int value;
    int mask;
    int i;
    void *p;
    switch (mode) {
    case 2:
        if (WORD(DwcMatch_GetWork(),0x1a0) == 1) {
            if (data[0] == 1) WORD(DwcMatch_GetWork(),0x20c) = 0;
            index = data[1];
            ((struct Context *)DwcMatch_GetWork())->ids[index] = data[2];
            p = DwcMatch_GetWork();
            ((struct Context *)p)->slots[index] = WORD(DwcMatch_GetWork(),0x200);
            if (BYTE(DwcMatch_GetWork(),0x15) == 0 || BYTE(DwcMatch_GetWork(),0x15) == 1) {
                p = DwcMatch_GetWork();
                BYTE(p,0x16) = BYTE(DwcMatch_GetWork(),0xd);
            }
            BYTE(DwcMatch_GetWork(),0x1ad) = 0;
            DwcMatch_SetState(9);
        }
        func_0204bb5c(a,3);
        break;
    case 3:
        if (WORD(DwcMatch_GetWork(),0x1a0) == 0x10) {
            WORD(DwcMatch_GetWork(),0x1d4) |= 1 << a;
            value = data[0] | (data[1] << 8);
            if (value > HALF(DwcMatch_GetWork(),0x1b0)) HALF(DwcMatch_GetWork(),0x1b0) = value;
            mask = func_0204b0d0(0);
            if (mask != WORD(DwcMatch_GetWork(),0x1d4)) return;
            for (i = 1; i <= BYTE(DwcMatch_GetWork(),0xd); i++) {
                func_0204bb5c(((struct Context *)DwcMatch_GetWork())->ids[i],4);
            }
            DwcMatch_SetState(0x11);
        } else {
            func_0204bb5c(a,4);
        }
        break;
    case 4:
        if (WORD(DwcMatch_GetWork(),0x1a0) != 9) return;
        func_0204c40c(4);
        break;
    }
}

