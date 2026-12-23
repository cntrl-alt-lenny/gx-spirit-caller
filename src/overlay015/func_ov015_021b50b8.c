typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { int index; u16 first,last,previous,other,pad0c,saved; int pad10; int active; } State;
typedef struct { char pad0[8]; int mode,state,trigger; void (*callback)(int); int target; short rectX,rectY; u16 rectW,rectH; } Widget;
typedef struct { char pad0[0x70]; unsigned flag0:1, flag1:1, rest:30; } Panel;
extern char data_ov015_021b5e44[];
extern char data_ov015_021b5e54[];
extern void func_0207ec68(State *s);
extern void func_0207ed94(State *s);
extern int func_0207f05c(State *s, void *p, u16 n);
extern void func_0208c884(unsigned short *a0, int a1);
extern void func_0208c940(void);
extern int func_020b3870(int numerator, int denominator);
extern int func_ov015_021b2924(Widget *self, void *rngArg, int arg2);
/* The definition takes (rng, dst) only. This caller also has the list start in
 * r2 at the call; passing it as a third argument is inferred from that, as in
 * func_ov015_021b5818. */
extern int func_ov015_021b405c(void *rng, char **dst, char *entries);
int func_ov015_021b50b8(void) {
    int i;
    char *base = data_ov015_021b5e44;
    int result = 0;
    char *p = data_ov015_021b5e54;
    char *dst;
    int counts[2] = {0, 0};
    char *p2;
    char *q;
    int value;
    int j;
    for (i = 0; i < 2; p += 0x41c, i++) {
        func_0207ed94((State *)p);
        func_0207ec68((State *)p);
    }
    dst = base + 0x448;
    counts[1] += func_ov015_021b405c(base + 0x42c, &dst, dst);
    counts[1] += func_ov015_021b2924((Widget *)(base + 0x850), base + 0x42c, (int)&dst);
    p2 = base + 0x2c;
    q = base + 0x10;
    for (j = 0; j < 2; p2 += 0x41c, q += 0x41c, j++) {
        if (counts[j] > 0) func_0207f05c((State *)q, p2, (u16)counts[j]);
    }
    *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | 0x1800;
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | 0x1f00;
    *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & ~3) | 2;
    *(volatile u16 *)0x0400100a = *(volatile u16 *)0x0400100a & ~3;
    *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & ~3) | 1;
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & ~3) | 3;
    func_0208c940();
    *(volatile u32 *)0x04001000 |= 0x10000;
    *(int *)(base + 0xc) -= 0x1000;
    if (*(int *)(base + 0xc) < 0) *(int *)(base + 0xc) = 0;
    value = func_020b3870(-(*(int *)(base + 0xc) << 4), *(int *)(base + 0x8));
    func_0208c884((u16 *)0x0400006c, value);
    func_0208c884((u16 *)0x0400106c, value);
    if (*(int *)(base + 0xc) == 0) {
        func_0208c884((u16 *)0x0400006c, 0);
        func_0208c884((u16 *)0x0400106c, 0);
        (*(Panel **)(base + 0x848))->flag1 = 0;
        *(u32 *)(base + 0x8f4) &= ~1;
        *(int *)base = 2;
        result = 1;
    }
    return result;
}
