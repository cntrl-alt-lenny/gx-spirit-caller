/* Ov002_ResolveDarkWorldLightning: global 3-way switch. */
typedef unsigned short u16;
struct S { u16 f0; u16 bit0:1; u16 rest:15; };
extern char data_ov002_022ce1a8[];
extern int Ov002_TryDestroyFirstTarget(struct S *self);
extern void Ov002_RequestDiscard(int player, int count, int monstersOnly, int opposingEffect);
int Ov002_ResolveDarkWorldLightning(struct S *self) {
    switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
    case 0x80:
        if (Ov002_TryDestroyFirstTarget(self) != 0) return 0x7f;
        break;
    case 0x7f:
        Ov002_RequestDiscard(self->bit0, 1, 0, 0);
        break;
    }
    return 0;
}
