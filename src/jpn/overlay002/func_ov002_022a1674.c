typedef struct { int f0; int f4; char pad[0x2c]; int f34; } ObjA16;
typedef struct { char pad[0xd4]; int fd4; } StateA;
typedef struct { char pad[0x52]; unsigned short f52; } InputState;
typedef struct { unsigned short active; } Menu;
extern StateA data_ov002_022d0e4c;
extern InputState data_02104acc;
extern Menu data_ov002_022d19bc;
extern int func_ov002_022a1760(int *p);
extern int func_ov002_022a1780(ObjA16 *s, int mode);
extern unsigned int func_02006160(void);
extern unsigned int func_02006178(void);
extern void func_02006110(int *out_a, int *out_b);
extern int func_ov002_022ae44c(Menu *menu, int x, int y);
static inline int state_active(void) { return data_ov002_022d0e4c.fd4 > 0; }
int func_ov002_022a1674(ObjA16 *s)
{
    int x, y;
    if (!s->f0) return 0;
    switch (state_active()) { case 0:
        if (func_02006178() || func_02006160()) {
            if (!func_ov002_022a1780(s, 0)) {
                func_02006110(&x, &y);
                if (func_ov002_022ae44c(&data_ov002_022d19bc, x, y) < 0) {
                    if (func_ov002_022a1760((int *)s) || func_ov002_022a1780(s, 1)) return 0;
                }
            }
        }
        if (data_02104acc.f52 & 0x300) return 0;
    }
    return 1;
}
