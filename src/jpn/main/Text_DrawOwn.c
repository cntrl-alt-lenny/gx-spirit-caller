typedef struct {
    char pad[0x24];
    unsigned int f24;
} Arg_02005240;

extern int gTextSettings[];
extern void func_020033e0(int *stride, int code, int dst, int x, int y, int size);
extern void Text_Layout(Arg_02005240 *a0, int a1, int a2, int a3, int a4, int a5, void *fn);

void Text_DrawOwn(Arg_02005240 *a0, int a1, int a2, int a3, int a4, int a5) {
    gTextSettings[4] = 0;
    gTextSettings[2] = (a0->f24 << 11) >> 28;
    a0->f24 |= 0x10000;
    Text_Layout(a0, a1, a2, a3, a4, a5, func_020033e0);
}
