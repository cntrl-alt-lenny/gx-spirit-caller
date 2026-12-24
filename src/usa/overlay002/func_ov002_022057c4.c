typedef unsigned short u16;
struct Card { u16 id; u16 player:1; u16 pad:11; u16 field:2; u16 rest:2; };
extern int Card_IsMonster(int x);
extern unsigned int Card_GetIcon(int id);
extern int Ov002_GetEffectDamageSides(struct Card *card);
extern char data_ov002_022cf098[];
int func_ov002_022057c4(struct Card *self, struct Card *card) {
    if (card == 0) return 0;
    if (Card_IsMonster(card->id) == 0) {
        if (card->field != 0) return 0;
        if (Card_GetIcon(card->id) == 4) return 0;
    }
    if (self->id == 0x15ab) {
        if (*(int *)(data_ov002_022cf098 + ((1 - self->player) & 1) * 0x868) == 0) return 0;
    }
    if (card->player == self->player)
        return (Ov002_GetEffectDamageSides(card) & 1) > 0;
    else
        return (Ov002_GetEffectDamageSides(card) & 2) > 0;
}
