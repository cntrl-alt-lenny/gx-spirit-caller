#include "../game/ov002_effect_steps.h"
#include "../game/ov002_choose_targets.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"
#include "../game/ov002_summon_rules.h"

/* Destroys the target, then the player may set a card from the hand. The computer never does. */
int Ov002_ResolveDustTornado(Ov002Effect *effect) {
    u32 i;
    int found;

    if (effect->effectNegated) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        return Ov002_TryDestroyFirstTarget(effect) ? 0x7f : 0;
    case 0x7f:
        if (DUEL.players[effect->player & 1].handCount == 0) {
            return 0;
        }
        if (Ov002_CanSetSpellOrTrap(effect->player) == 0) {
            return 0;
        }
        found = 0;
        for (i = 0; i < DUEL.players[effect->player & 1].handCount; i++) {
            if (Ov002_CountListableCards(effect->player, effect->id, i) != 0) {
                found = 1;
                break;
            }
        }
        if (!found) {
            return 0;
        }
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            TURN.dialogResult = 0;
        } else {
            Ov002_AskYesNo(0x2d);
        }
        return 0x7e;
    case 0x7e:
        if (TURN.dialogResult == 0) {
            return 0;
        }
        Ov002_RequestChooseHandCard(effect->player, effect->id);
        return 0x7d;
    case 0x7d:
        Ov002_QueuePlaceSpellOrTrap(effect->player, DUEL.replyValues[0], 0);
        return 0;
    }
    return 0;
}
