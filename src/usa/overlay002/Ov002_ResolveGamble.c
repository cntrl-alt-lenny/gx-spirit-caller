#include "../game/ov002_duel.h"

struct Input {
    unsigned short value;
    unsigned short side : 1;
    unsigned short field : 5;
    unsigned short rest : 10;
    unsigned short pad : 2;
    unsigned short blocked : 1;
    unsigned short rest2 : 13;
};
extern unsigned char data_ov002_022ce1a8[];
extern int data_ov002_022cd664[];

extern int Ov002_AskForCoinChoice(int text);
extern unsigned int Ov002_Random(unsigned int upperBound);
extern int Ov002_DrawCards(int player, int count);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
extern void Ov002_RequestCoinToss(int player, int slot, int count, int prediction);
int Ov002_ResolveGamble(struct Input *p) {
    if (p->blocked) return 0;
    switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
    case 0x80:
        if (data_ov002_022cd664[p->side] == 1)
            data_ov002_022cf08c.dialogResult = Ov002_Random(2);
        else
            Ov002_AskForCoinChoice(0x38);
        return 0x7f;
    case 0x7f:
        Ov002_RequestCoinToss(p->side, p->field, 1, data_ov002_022cf08c.dialogResult);
        return 0x7e;
    case 0x7e:
        if (data_ov002_022cf08c.replyValues[1]) {
            unsigned int side = p->side;
            unsigned int value = data_ov002_022cf08c.players[side & 1].handCount;
            if (value < 5)
                Ov002_DrawCards(side, 5 - value);
        } else {
            Ov002_AddPlayerEffect(p->side, p->value, 0x21, 0);
        }
        return 0xa;
    default: return 0;
    }
}
