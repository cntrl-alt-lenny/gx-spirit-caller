extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c4[];
extern char data_ov002_022cf0c8[];
extern char data_ov002_022cf0cc[];
extern int func_ov002_021c1c6c(int a, int b);
extern int func_ov002_021b9dec(int a, int b);
extern int func_ov002_021b3dec(int arg0, int arg1, int arg2);
extern int func_ov002_021b4040(int arg0, int arg1, int arg2);
extern int func_ov002_021bd0b8(int player);
struct Slot { unsigned int id:13; unsigned int rest:19; char pad[16]; };
int func_ov002_021bfe70(int a, int b) {
    int state = func_ov002_021c1c6c(a,b);
    int off = (a & 1) * 0x868;
    int idx = b * 20;
    unsigned int v = *(unsigned int *)(data_ov002_022cf0cc + off + idx);
    unsigned int h = *(unsigned short *)(data_ov002_022cf0c4 + off + idx);
    if ((h & ~((v >> 6) & 1)) & ~(((v >> 1) | (v >> 2)) & 1)) {
        switch (func_ov002_021b9dec(a,b)) {
        case 0x147d: return 0;
        case 0x1505: case 0x1644: case 0x1958: case 0x1a4e:
            if ((*(unsigned int *)(data_ov002_022cf0cc + off + idx) >> 22) & 1) return 0;
            if (func_ov002_021b4040(a,b,0x1505) != -1) return 0;
            break;
        case 0x127d: case 0x127e: case 0x127f: case 0x12a5: case 0x154a:
            if (func_ov002_021bd0b8(1-a) != 0) return 0;
            break;
        case 0x1a79:
            if (*(int *)(data_ov002_022cf0c8 + off + idx) != 0) {
                if (func_ov002_021b4040(a,b,0x1505) == 1) return 0;
            }
            break;
        }
    }
    if (func_ov002_021b3dec(a,11,0x15ff) != 0) {
        if (func_ov002_021b4040(1-a,11,0x15ff) != -1) return 0;
    }
    if ((state & 2) <= 0) {
        int i;
        struct Slot *s;
        int other = 1-a;
        s = (struct Slot *)(data_ov002_022cf08c + (other & 1)*0x868 + 0x30);
        for (i=0; i<=4; i++,s++) {
            if (s->id != 0) {
                if (func_ov002_021b3dec(other,i,0x17fc) != 0) return 0;
            }
        }
    }
    if (func_ov002_021b3dec(a,b,0x1619) != 0) return 0;
    if (func_ov002_021b3dec(a,b,0x1890) != 0) return 0;
    if (func_ov002_021b3dec(a,11,0x1669) != 0) return 0;
    return func_ov002_021b3dec(a,11,0x195b) == 0;
}



