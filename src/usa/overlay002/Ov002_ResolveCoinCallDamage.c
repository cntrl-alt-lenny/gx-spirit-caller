#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

typedef struct {
    char pad[0x5a8];
    int state;
} State;

extern State gOv002_Chain;
extern int gOv002_PlayerTypes[];

extern unsigned int Ov002_Random(unsigned int upperBound);
extern int Ov002_AskForCoinChoice(int text);
extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);
extern void Ov002_RequestCoinToss(int player, int slot, int count, int prediction);

int Ov002_ResolveCoinCallDamage(Ov002Effect *o)
{
    switch (gOv002_Chain.state) {
    case 0x80:
        if (gOv002_PlayerTypes[o->player] == 1) {
            gOv002_Duel.dialogResult = Ov002_Random(2);
        } else {
            Ov002_AskForCoinChoice(0x38);
        }
        return 0x7f;
    case 0x7f:
        Ov002_RequestCoinToss(o->player, o->slot, 1, gOv002_Duel.dialogResult);
        return 0x7e;
    case 0x7e:
        if (gOv002_Duel.replyValues[1] != 0) {
            Ov002_DealEffectDamage(o, 1 - o->player, 0x3e8);
        } else {
            Ov002_DealEffectDamage(o, o->player, 0x3e8);
        }
        return 0;
    }
    return 0;
}
