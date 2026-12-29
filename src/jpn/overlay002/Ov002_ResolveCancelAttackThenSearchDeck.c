#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_resolve_moves.h"

/* Negates the attack, once, then adds the chosen deck card to the hand. EFFECTS.targetIndex
 * records that the negation was queued. */
int Ov002_ResolveCancelAttackThenSearchDeck(Ov002Effect *effect, Ov002Effect *previous) {
    if (EFFECTS.resolveResult == 0x80) {
        int player = BATTLE.player;
        int slot = BATTLE.slot;
        int side = player & 1;

        if (ACTIVE(side * (int)sizeof(Ov002Player), slot) != 0 &&
                Ov002_IsSlotUnaffectedByEffect(effect, player, slot) == 0) {
            if (EFFECTS.targetIndex == 0) {
                u32 flags = TURN.flags;
                if (flags & 1) {
                    return 0;
                }
                if (!((flags >> 1) & 1)) {
                    return 0;
                }
                Ov002_QueueCommand(
                        (u16)((BATTLE.player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_NEGATE_ATTACK),
                        (u16)BATTLE.slot, 0, 0);
                EFFECTS.targetIndex = 1;
                return 0x80;
            }
        } else {
            return 0;
        }
    }
    return Ov002_ResolveAddDeckChoiceToHand(effect, previous);
}
