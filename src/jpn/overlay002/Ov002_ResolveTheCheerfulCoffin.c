#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

struct State { char pad[0x5a8]; int state; int count; };
extern struct State gOv002_Chain;
extern int gOv002_PlayerTypes[];

extern int Ov002_CanActivateWithAnyMonsterInHand(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_AskYesNo(int text);
extern void Ov002_RequestDiscard(int player, int count, int monstersOnly, int opposingEffect);
extern int Ov002_AiPrefersDiscard(int id, int mode, int includeOptional);
int Ov002_ResolveTheCheerfulCoffin(Ov002Effect *self, Ov002Effect *arg1) {
    int player = self->player;
    unsigned i, count;
    if (self->effectNegated) return 0;
    switch (gOv002_Chain.state) {
    case 0x80:
        gOv002_Chain.count = 3;
        return 0x7d;
    case 0x7f:
        if (gOv002_Chain.count == 0) return 0;
        if (Ov002_CanActivateWithAnyMonsterInHand(self, arg1) == 0) return 0;
        if (gOv002_PlayerTypes[player] == 1) {
            gOv002_Duel.dialogResult = 0;
            count = gOv002_Duel.players[player & 1].handCount;
            for (i=0; i < count; i++) {
                if (Ov002_AiPrefersDiscard(gOv002_Duel.players[player & 1].hand[i].id, 0, 0))
                    gOv002_Duel.dialogResult = 1;
                count = gOv002_Duel.players[player & 1].handCount;
            }
        } else {
            Ov002_AskYesNo(0x28);
        }
        return 0x7e;
    case 0x7e:
        return gOv002_Duel.dialogResult ? 0x7d : 0;
    case 0x7d:
        Ov002_RequestDiscard(player, 1, 1, 0);
        --gOv002_Chain.count;
        return 0x7f;
    }
    return 0;
}
