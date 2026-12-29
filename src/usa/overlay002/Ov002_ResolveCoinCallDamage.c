#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_request.h"

int Ov002_ResolveCoinCallDamage(Ov002Effect *o)
{
    switch (gOv002_Chain.resolveResult) {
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
