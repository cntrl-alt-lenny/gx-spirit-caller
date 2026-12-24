typedef struct {
    unsigned short f0;
    unsigned short flag0 : 1;
    unsigned short field : 5;
    unsigned short : 10;
    int pad[6];
    int slots[3];
    int pad2[5];
    int a;
    int pad3;
    int b;
} Obj;

typedef struct {
    unsigned short bit0 : 1;
    unsigned short val5 : 5;
    unsigned short val8 : 8;
    unsigned short : 2;
} Bits;

extern char data_ov002_022d1830[];
extern char data_ov002_022d0e4c[];
extern int func_ov002_022ae5dc(unsigned short *p);
extern void func_ov002_0225968c(int bit0, int val5, int val8, int flag);
extern void func_ov002_0229a304(int flag);
extern void func_ov002_022ae884(Obj *p, unsigned short v);
extern int Sound_PlayEffect(int a0, int r1, int r2, int r3);

void func_ov002_022ae994(Obj *self) {
    int flag = func_ov002_022ae5dc(&self->f0);
    unsigned short value;
    *(unsigned short *)&value = *(unsigned short *)(data_ov002_022d1830 + 0x90);
    int mode = flag ? 12 : 11;
    func_ov002_0225968c(((const Bits *)&value)->bit0, ((const Bits *)&value)->val5, ((const Bits *)&value)->val8, mode);
    if (*(int *)(data_ov002_022d0e4c + 0xc8) != 0)
        func_ov002_0229a304(0);
    func_ov002_022ae884(self, 0);
    if (flag == 0)
        Sound_PlayEffect(0x3a, -1, 0, 1);
}















