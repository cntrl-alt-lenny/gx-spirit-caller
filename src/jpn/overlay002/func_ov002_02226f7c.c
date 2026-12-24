typedef unsigned short u16;
struct S { u16 f0; u16 bit0:1; u16 rest:15; };
extern char data_ov002_022ce1a8[];
extern void Ov002_AddPlayerEffect(int bit0, u16 f0, int a, int b);
extern int func_ov002_02211a74(struct S *self, int arg);
int func_ov002_02226f7c(struct S *self, int arg) {
    if (*(int *)(data_ov002_022ce1a8 + 0x5a8) == 0x80) {
        Ov002_AddPlayerEffect(self->bit0, self->f0, 1, 0);
    }
    return func_ov002_02211a74(self, arg);
}
