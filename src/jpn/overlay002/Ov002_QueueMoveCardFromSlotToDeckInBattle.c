#include "../game/ov002_battle.h"
#include "game/ov002_command_ids.h"
#include "../game/ov002_effect_steps.h"

extern int Ov002_GetBattleCardIdBeforeAliases(Ov002Slot *p);
extern int Card_IsToken(int id);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueDependentDepartures(Ov002Slot *self, int player, int slot, int flags);

/* An Ov002MoveLocation packed into one command argument. */
#define MOVE_LOCATION(player, area, index) \
    (((player) & 1) | (((area) & 0x1f) << 1) | ((index) << 6))

/* Sends the battle's attacker (combatant 0) or target (1) to its owner's deck. A Token is
 * destroyed instead. Returns 0 if the effect cannot touch the card or there is none. */
int Ov002_QueueMoveCardFromSlotToDeckInBattle(Ov002Effect *effect, int combatant) {
    unsigned long flags = 0;
    int player = combatant == 0 ? BATTLE.player : BATTLE.other;
    int slot = combatant == 0 ? BATTLE.slot : BATTLE.otherSlot;
    int id = Ov002_GetBattleCardIdBeforeAliases(&BATTLE.savedSlots[combatant]);
    int copy = COPY(BATTLE.savedSlots[combatant].card);

    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) return 0;
    if (id != 0) {
        if (Card_IsToken(id) != 0) {
            /* 0x10 is none of the destination areas. */
            Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_DESTROY_CARD),
                    (u16)((slot & 0xff) | 0xff00), 0x10, (u16)copy);
        } else {
            int effectPlayer = effect->player;
            int owner = BATTLE.savedSlots[combatant].card.player;

            if (effectPlayer != player) flags |= 1;
            Ov002_QueueCommand(DUEL_CMD_MOVE_CARD_FROM_SLOT,
                    (u16)MOVE_LOCATION(player, slot, 0x3ff), (u16)MOVE_LOCATION(owner, DECK, 1),
                    (u16)flags);
        }
        Ov002_QueueDependentDepartures(&BATTLE.savedSlots[combatant], player, slot, flags);
        return 1;
    }
    return 0;
}
