#include "../game/ov002_duel.h"

typedef struct {
    u16 a;
    u16 b : 1;
    u16 c : 5;
    u16 pad : 10;
} Obj;

typedef struct {
    char pad[0x5a8];
    int state;
} State;

extern State data_ov002_022ce1a8;
extern int data_ov002_022cd664[];

extern int Ov002_Random(int upperBound);
extern int Ov002_AskForCoinChoice(int text);
extern int Ov002_DealEffectDamage(Obj *card, int side, int amount);
extern void Ov002_RequestCoinToss(int player, int slot, int count, int prediction);

int Ov002_ResolveCoinCallDamage(Obj *o)
{
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (data_ov002_022cd664[o->b] == 1) {
            data_ov002_022cf08c.dialogResult = Ov002_Random(2);
        } else {
            Ov002_AskForCoinChoice(0x38);
        }
        return 0x7f;
    case 0x7f:
        Ov002_RequestCoinToss(o->b, o->c, 1, data_ov002_022cf08c.dialogResult);
        return 0x7e;
    case 0x7e:
        if (data_ov002_022cf08c.replyValues[1] != 0) {
            Ov002_DealEffectDamage(o, 1 - o->b, 0x3e8);
        } else {
            Ov002_DealEffectDamage(o, o->b, 0x3e8);
        }
        return 0;
    }
    return 0;
}
