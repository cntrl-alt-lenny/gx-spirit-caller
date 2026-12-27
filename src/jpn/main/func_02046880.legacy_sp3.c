extern void *gDwcControl;
extern int Dwc_GetRandomValue(int limit);
extern int func_02064f10(int addr, int port, int buf);
extern int func_0206277c(void *a, int b, int c, int d, void *fn);
extern int func_020463f0(int code);
extern void func_02062728(void *a, void *fn);
extern void func_02062494(void *a, void *value);
extern void func_02045c10(void *arg0);
extern void func_020503dc(int unused, void *obj, int a, int b, int amount, char *text);
extern int func_0205063c(int unused, int address, int port, unsigned char *text, int length);

int func_02046880(void) {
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
    r = func_02064f10(0, masked, 0);
    result = func_0206277c(gDwcControl, r,
                            *(int *)((char *)p1 + 0x14),
                            *(int *)((char *)p1 + 0x18),
                            func_02045c10);

    if (func_020463f0(result) != 0) {
        return result;
    }

    func_02062728(*(void **)gDwcControl, func_020503dc);
    func_02062494(*(void **)gDwcControl, func_0205063c);
    return result;
}
