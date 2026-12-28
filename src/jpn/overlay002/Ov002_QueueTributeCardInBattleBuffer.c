#include "game/card_ids.h"
#include "game/ov002_areas.h"
#include "../game/ov002_battle.h"
#include "game/ov002_command_ids.h"

extern Ov002Slot gOv002_SavedBattleSlots[];
extern int Ov002_GetBattleCardIdBeforeAliases(Ov002Slot *slot);
extern int Card_IsToken(int id);
extern int Ov002_GoesToGrave(int arg0);
extern int Ov002_IsBattleCardEffectEnabled(Ov002BattleCard *card);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_HandleSlotDepartureEffects(SlotDepartureEvent event, Ov002Slot *self, int arg2, u32 flags);
extern void Ov002_RecordEvent(int event, u32 details);
extern void Ov002_QueueDependentDepartures(Ov002Slot *self, int player, int slot, int flags);

/* Tributes a card of the battle, working from its saved slot: combatant 0 is the attacker, 1 the
 * target. It goes to the Grave, or to the removed cards if it is a Token, an enabled Dark
 * Magician of Chaos, or Ov002_GoesToGrave says no. Returns 0 if the slot holds no card. */
int Ov002_QueueTributeCardInBattleBuffer(int combatant) {
    int player = combatant == 0 ? BATTLE.player : BATTLE.other;
    int slot = combatant == 0 ? BATTLE.slot : BATTLE.otherSlot;
    Ov002Slot *saved = &gOv002_SavedBattleSlots[combatant];
    int cardId = Ov002_GetBattleCardIdBeforeAliases(saved);
    int copy = COPY(saved->card);
    if (cardId != 0) {
        int flags = 0;
        int toGrave = !Ov002_GoesToGrave(copy) == 0 && Card_IsToken(cardId) == 0;
        SlotDepartureEvent event = {0};

        if (cardId == DARK_MAGICIAN_OF_CHAOS) {
            if (Ov002_IsBattleCardEffectEnabled(&gOv002_BattleSides[BATTLE.player ^ combatant]) != 0)
                toGrave = 0;
        }
        event.copy = copy;
        event.controller = player;
        event.slot = slot;
        event.battlePosition = saved->battlePosition;
        event.faceUp = saved->faceUp;
        event.sourcePlayer = player;
        event.countsAsDestroyed = 1;
        event.skipCheck = 0;
        event.destination = toGrave ? GRAVE : REMOVED;
        Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_TRIBUTE_CARD),
                (u16)slot, (u16)event.destination, (u16)event.copy);
        Ov002_HandleSlotDepartureEffects(event, saved, 0, 0);
        if (Card_IsToken(cardId) == 0) Ov002_RecordEvent(0x1b, event.raw);
        if (toGrave) flags |= 0x1000000;
        Ov002_QueueDependentDepartures(saved, player, slot, flags);
        return 1;
    }
    return 0;
}
