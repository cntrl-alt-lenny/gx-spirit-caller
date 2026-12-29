#include "../game/ov002_effect_steps.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_request.h"
#include "../game/ov002_resolve_moves.h"

#define MSG_CALL_COIN 0x38

/* A correct coin call destroys the target. */
int Ov002_ResolveKryuel(Ov002Effect *effect, Ov002Effect *previous) {
    int target;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_IsTargetStillThere(effect, 0, 0)) {
            target = Ov002_GetTargetSlot(effect, 0);
            if (Ov002_EffectStillFitsSlot(effect, (u8)target, (u8)((u16)target >> 8))) {
                if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
                    DUEL.dialogResult = Ov002_Random(2);
                } else {
                    Ov002_AskForCoinChoice(MSG_CALL_COIN);
                }
                return 0x7f;
            }
        }
        return 0;
    case 0x7f:
        Ov002_RequestCoinToss(effect->player, effect->slot, 1, DUEL.dialogResult);
        return 0x7e;
    case 0x7e:
        /* replyValues[1] counts the correct calls. */
        if (DUEL.replyValues[1] == 0) {
            return 0;
        }
        return Ov002_ResolveDestroyTarget(effect, previous);
    }
    return 0;
}
