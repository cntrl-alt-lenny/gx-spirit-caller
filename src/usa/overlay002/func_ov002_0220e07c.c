typedef unsigned short u16;
struct Card {
    u16 id;
    u16 side : 1;
    u16 pad : 11;
    u16 kind : 2;
    u16 rest : 2;
};
extern int Card_IsMonster(int x);
extern unsigned int Card_GetIcon(int id);
extern int Ov002_GetEffectDamageSides(struct Card *card);
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0a4[];
int func_ov002_0220e07c(struct Card *self, struct Card *card) {
    if (card == 0) return 0;
    if (Card_IsMonster(card->id) == 0) {
        if (card->kind != 0) return 0;
        if (Card_GetIcon(card->id) == 4) return 0;
    }
    switch (self->id) {
    case 0x1b23:
        if (*(int *)(data_ov002_022cf08c + 0x10) == 0) return 0;
        if (*(int *)(data_ov002_022cf08c + 0x878) == 0) return 0;
        break;
    case 0x1b24:
        if (*(int *)(data_ov002_022cf0a4 + (self->side & 1) * 0x868) == 0) return 0;
        break;
    }
    return Ov002_GetEffectDamageSides(card) > 0;
}
