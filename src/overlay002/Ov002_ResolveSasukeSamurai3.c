/* Ov002_ResolveSasukeSamurai3: C-39f self-consumed — helper(1-bit0, 7 - table[1-bit0]); return 0. */
typedef unsigned short u16;
struct S { u16 f0; u16 bit0:1; u16 rest:15; };
extern char gOv002_HandCounts[];
extern int Ov002_DrawCards(int player, int count);
int Ov002_ResolveSasukeSamurai3(struct S *self) {
    unsigned int v = *(unsigned int *)(gOv002_HandCounts + ((1 - self->bit0) & 1) * 0x868);
    Ov002_DrawCards(1 - self->bit0, 7 - (int)v);
    return 0;
}
