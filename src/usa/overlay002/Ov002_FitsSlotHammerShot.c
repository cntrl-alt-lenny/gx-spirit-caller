typedef struct {
    unsigned int lo : 13;
    unsigned int hi : 19;
} Bits32;

typedef struct {
    unsigned short pad : 8;
    unsigned short b : 8;
} Bits16;

extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c2[];
extern char data_ov002_022cf0c4[];
extern int Ov002_GetSlotAttack(int a, int b);

int Ov002_FitsSlotHammerShot(unsigned short *p, int a, int b) {
    int off;
    char *q;
    if (b >= 5) {
        return 0;
    }
    off = (a & 1) * 0x868;
    q = data_ov002_022cf08c + off;
    if (((Bits32 *)(q + 0x30 + b * 20))->lo == 0) {
        return 0;
    }
    if (*(unsigned short *)(data_ov002_022cf0c4 + off + b * 20) == 0) {
        return 0;
    }
    if (*(unsigned short *)(data_ov002_022cf0c2 + off + b * 20) != 0) {
        return 0;
    }
    if (((Bits16 *)(p + 3))->b != 0) {
        return p[4] == Ov002_GetSlotAttack(a, b);
    }
    return 1;
}
