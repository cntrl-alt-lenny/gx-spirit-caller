extern void *gDwcControl;
extern int Dwc_GetRandomValue(int limit);
extern int func_02064f84(int addr, int port, int buf);
extern int func_020627f0(void *a, int b, int c, int d, void *fn);
extern int func_02046498(int code);
extern void func_0206279c(void *a, void *fn);
extern void func_02062508(void *a, void *value);
extern void func_02045cb8(void *arg0);
extern void func_02050450(int unused, void *obj, int a, int b, int amount, char *text);
extern int func_020506b0(int unused, int address, int port, unsigned char *text, int length);

int func_020468ec(void) {
    void *p1;
    int a;
    int masked;
    int r;
    int result;

    if (*(void **)gDwcControl != 0) {
        return 0;
    }

    a = Dwc_GetRandomValue(0x4000);
    masked = (unsigned short)(a + 0xc000);
    p1 = gDwcControl;
    r = func_02064f84(0, masked, 0);
    result = func_020627f0(gDwcControl, r,
                            *(int *)((char *)p1 + 0x14),
                            *(int *)((char *)p1 + 0x18),
                            func_02045cb8);

    if (func_02046498(result) != 0) {
        return result;
    }

    func_0206279c(*(void **)gDwcControl, func_02050450);
    func_02062508(*(void **)gDwcControl, func_020506b0);
    return result;
}
