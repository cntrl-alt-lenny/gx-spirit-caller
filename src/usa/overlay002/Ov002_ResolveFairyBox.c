#include "../game/ov002_battle.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_request.h"
#include "../game/ov002_resolve.h"

#define MSG_CALL_COIN 0x38

/* On an attack by the other player, a correct coin call links this card to the attacker. */
int Ov002_ResolveFairyBox(Ov002Effect *effect) {
    u32 slot, player;

    if (effect->effectNegated) {
        return 0;
    }
    slot = effect->slot;
    player = effect->player;
    if (effect->copy != (DUEL.players[player & 1].slots[slot].card.index * 2 +
                                DUEL.players[player & 1].slots[slot].card.player)) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (effect->event != EVENT_ATTACK) {
            return 0;
        }
        if (effect->value == 0) {
            return 0;
        }
        if (BATTLE.player == player) {
            return 0;
        }
        if (gOv002_PlayerTypes[player] == COMPUTER) {
            DUEL.dialogResult = Ov002_Random(2);
        } else {
            Ov002_AskForCoinChoice(MSG_CALL_COIN);
        }
        return 0x7f;
    case 0x7f:
        Ov002_RequestCoinToss(player, slot, 1, DUEL.dialogResult);
        return 0x7e;
    case 0x7e:
        /* replyValues[1] counts the correct calls. */
        if (DUEL.replyValues[1]) {
            Ov002_TryAddSlotEffect(effect, BATTLE.player, BATTLE.slot,
                    (u16)((u8)player | ((u8)slot << 8)), 7, 0);
        }
        return 0xa;
    default:
        return 0;
    }
}
