typedef unsigned short u16;
struct S { u16 f0; u16 bit0:1; u16 b1_5:5; u16 rest:10; };
extern void func_ov002_0226af00(int arg0, unsigned short arg1, int arg2);
int Ov002_StartTheLittleSwordsmanOfAile(struct S *self) {
    unsigned char lo = self->bit0;
    unsigned char hi = self->b1_5;
    func_ov002_0226af00(self->bit0, (u16)(lo | (hi << 8)), 1);
    return 1;
}
