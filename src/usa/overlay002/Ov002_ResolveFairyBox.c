#include "../game/ov002_battle.h"
#include "../game/ov002_effect_steps.h"

#define MSG_CALL_COIN 0x38

extern int Ov002_AskForCoinChoice(int text);
extern unsigned int Ov002_Random(unsigned int upperBound);
extern int Ov002_TryAddSlotEffect(Ov002Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter, u16 value);
extern void Ov002_RequestCoinToss(int player, int slot, int count, int prediction);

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
