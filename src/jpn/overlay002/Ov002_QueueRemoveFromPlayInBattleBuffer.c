#include "game/card_ids.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "game/ov002_command_ids.h"

extern int Ov002_GetBattleCardIdBeforeAliases(Ov002Slot *slot);
extern int Card_IsToken(int id);
extern int Ov002_IsSlotUnaffectedByEffect(Ov002Effect *effect, int player, int slot);
extern int Ov002_IsBattleCardEffectEnabled(Ov002BattleCard *card);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueDependentDepartures(Ov002Slot *self, int player, int slot, int flags);
extern Ov002Slot gOv002_SavedBattleSlots[];

/* Removes a card of the battle from play, working from its saved slot: combatant 0 is the
 * attacker, 1 the target. A Token is destroyed instead. Returns 0 if nothing was queued. */
int Ov002_QueueRemoveFromPlayInBattleBuffer(Ov002Effect *effect, int combatant, int flags) {
    int player = combatant == 0 ? BATTLE.player : BATTLE.other;
    int slot = combatant == 0 ? BATTLE.slot : BATTLE.otherSlot;
    int cardId = Ov002_GetBattleCardIdBeforeAliases(&gOv002_SavedBattleSlots[combatant]);
    int copy = COPY(gOv002_SavedBattleSlots[combatant].card);
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) return 0;
    if (cardId == MIRACLE_JURASSIC_EGG) {
        if (Ov002_IsBattleCardEffectEnabled(&gOv002_BattleSides[BATTLE.player ^ combatant]) != 0)
            return 0;
    }
    if (cardId != 0) {
        if (Card_IsToken(cardId) != 0) {
            Ov002_QueueCommand(
                    (u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_DESTROY_CARD),
                    (u16)((slot & 0xff) | 0xff00), 0x10, (u16)copy);
        } else {
            if (effect->player != player) flags |= 1;
            Ov002_QueueCommand(
                    (u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_REMOVE_FROM_PLAY),
                    (u16)((slot & 0xff) | 0xff00), (u16)flags, (u16)copy);
        }
        Ov002_QueueDependentDepartures(&gOv002_SavedBattleSlots[combatant], player, slot, flags);
        return 1;
    }
    return 0;
}
