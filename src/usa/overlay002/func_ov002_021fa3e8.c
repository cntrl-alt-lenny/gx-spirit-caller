typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short pad1 : 13;
    unsigned short bit14 : 1;
    unsigned short pad15 : 1;
    unsigned short low6 : 6;
    unsigned short value : 9;
    unsigned short top : 1;
} S021ff400;
extern int func_ov002_021ff310(S021ff400 *p, int unused1);
extern int func_ov002_021ca5b8(int arg0, int arg1);
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_021af8f0(int a, int b, int c, int d);
extern int *func_ov002_021afa94(void);
extern void func_ov002_021d8038(int arg0, void *arg1, int arg2);
extern struct { char pad[0x5b4]; int state; } data_ov002_022ce1a8;
int func_ov002_021fa3e8(S021ff400 *p, int arg) {
    switch (data_ov002_022ce1a8.state) {
    case 0:
        if (func_ov002_021ca5b8(p->bit0, p->bit0) == 0) return -1;
        if (func_ov002_021ff310(p, arg) == 0) return -1;
        func_ov002_021ae320(p->bit0, 0x56);
        data_ov002_022ce1a8.state++;
        return 0;
    case 1:
        func_ov002_021af8f0(p->bit0, 6, p->w0, p->value);
        data_ov002_022ce1a8.state++;
        return 0;
    case 2:
        func_ov002_021d8038(p->bit0, func_ov002_021afa94(), 0);
        data_ov002_022ce1a8.state++;
        return 0;
    default:
        return 1;
    }
}
