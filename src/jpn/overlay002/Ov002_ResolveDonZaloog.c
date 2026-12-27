typedef unsigned short u16;

struct F02223fe4_Self {
    u16 f0; u16 bit0 : 1; u16 rest : 15;
    u16 _4; u16 _6; u16 _8; u16 _a; u16 fc;
};

extern void Ov002_RequestRandomDiscard(int player, int opposingEffect, int count);
extern void Ov002_SendDeckTopToGrave(int x, int a, int b);

int Ov002_ResolveDonZaloog(struct F02223fe4_Self *self) {
    switch (self->fc) {
    case 1:
        Ov002_RequestRandomDiscard(1 - self->bit0, 1, 1);
        break;
    case 2:
        Ov002_SendDeckTopToGrave(1 - self->bit0, 2, 1);
        break;
    }
    return 0;
}
