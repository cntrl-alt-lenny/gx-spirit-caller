typedef struct {
    unsigned short flag : 1;
    unsigned short rest : 15;
} Hdr;

typedef struct {
    unsigned int cnt : 13;
    unsigned int rest : 19;
} Bits;

extern int func_ov002_021b8eec(int a0, int a1);
extern int func_ov002_021c1e10(void *a0, int a1, int a2);
extern int func_ov002_021c1fa4(void *a0, int a1, int a2, int a3);
extern char data_ov002_022cf08c[];

int func_ov002_021ebd98(void *a0, int a1, int a2) {
    if (a1 == ((Hdr *)((char *)a0 + 2))->flag) {
        return 0;
    }
    if (a2 < 5) {
        if (func_ov002_021b8eec(a1, a2) == 0) {
            return 0;
        }
    }
    if (((Bits *)(data_ov002_022cf08c + (a1 & 1) * 0x868 + a2 * 0x14 + 0x30))->cnt == 0) {
        return 0;
    }
    if (func_ov002_021c1e10(a0, a1, a2) == 0) {
        return 0;
    }
    return func_ov002_021c1fa4(a0, a1, a2, 1) != 0;
}
