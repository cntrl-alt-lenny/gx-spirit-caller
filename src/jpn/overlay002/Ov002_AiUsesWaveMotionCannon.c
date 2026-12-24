typedef unsigned short u16;
struct Obj230c {
    u16 id;
    u16 player : 1;
    u16 idx : 5;
    u16 pad : 6;
    u16 state : 2;
    u16 rest : 2;
};
extern int Ov002_GetSlotCounterBelowLimit(int player, int idx);
extern int Ov002_CountActiveCardsOf(int player, int code, int arg);
extern char data_ov002_022cf08c[];
int Ov002_AiUsesWaveMotionCannon(struct Obj230c *self)
{
    int count;
    if (self->state == 0) return 1;
    count = Ov002_GetSlotCounterBelowLimit(self->player, self->idx);
    if (*(int *)(data_ov002_022cf08c + ((1 - self->player) & 1) * 0x868) <= count * 1000) return 1;
    if (Ov002_CountActiveCardsOf(self->player, self->id, -1) > 1 && count >= 2) return 1;
    return 0;
}
