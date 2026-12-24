extern char *gTextSettings[];
extern void func_02003d78(int *a0, int a1, int a2, int a3, int a4, int a5);
extern int func_020038a0(int a, int b);
typedef struct { unsigned int rows[16]; } Tile;
extern void func_02002898(unsigned int src, int x, int y, int count, unsigned int pal, int stride, Tile *dst, int step);

void func_02003e78(int *a0, int a1, int a2, int a3, int a4, int a5) {
    if (a1 < 0x80) {
        func_02003d78(a0, a1, a2, a3, a4, a5);
    } else {
        func_02002898(func_020038a0(a1, a5), a3, a4, a5, (unsigned int)gTextSettings[2], *a0, (Tile *)a2, a5 / 2);
    }
}
