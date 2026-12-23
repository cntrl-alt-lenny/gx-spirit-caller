typedef struct {
    char _pad0[0x198];
    int x198;
    char _pad19c[0x2a4];
    char *x440;
    char _pad444[0x4];
    int x448;
    char _pad44c[0x4];
    char *x450;
    char _pad454[0x4];
    int x458;
} Session;

extern int func_02057ffc(void *ctx, void *buf, char *s);
extern void func_02057fc4(void *a0, void *a1, int a2);
extern char data_021008cc[];
extern char data_021008e4[];
extern char data_021006dc[];

int func_0205ae58(Session **pp, void *out) {
    Session *s = *pp;

    if (s->x448 > 0) {
        func_02057ffc(pp, out, data_021008cc);
        func_02057fc4(pp, out, s->x198);
        func_02057ffc(pp, out, s->x440);
        func_02057ffc(pp, out, data_021006dc);
        s->x448 = 0;
    }
    if (s->x458 > 0) {
        func_02057ffc(pp, out, data_021008e4);
        func_02057fc4(pp, out, s->x198);
        func_02057ffc(pp, out, s->x450);
        func_02057ffc(pp, out, data_021006dc);
        s->x458 = 0;
    }
    return 0;
}
