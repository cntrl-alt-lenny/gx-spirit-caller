extern char gTextSettings[];
extern void Text_SetPadding(void *p, int x, int y);
extern void func_02003400(int *stride, int code, int dst, int x, int y, int size);
extern void Text_Layout(int a, int b, int c, int d, int e, int f, void *fn);

void Text_DrawOwnWithDropShadow(void *a, int b, int c, int d, int e, int f) {
    unsigned int t;
    int hi;

    t = *(unsigned int *)((char *)a + 0x24);
    hi = (t << 11) >> 28;
    *(unsigned int *)((char *)a + 0x24) = t | 0x10000;
    t = (t << 7) >> 28;
    *(int *)(gTextSettings + 0x10) = 1;
    *(int *)(gTextSettings + 0x4) = t;
    Text_SetPadding(a, 0, 0);
    Text_Layout((int)a, b, c, d + 1, e + 1, f, func_02003400);
    *(int *)(gTextSettings + 0x10) = 0;
    *(int *)(gTextSettings + 0x8) = hi;
    Text_SetPadding(a, 1, 1);
    Text_Layout((int)a, b, c, d, e, f, func_02003400);
}
