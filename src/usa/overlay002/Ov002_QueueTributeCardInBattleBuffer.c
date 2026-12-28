#include "game/card_ids.h"
#include "game/ov002_areas.h"
#include "../game/ov002_battle.h"
#include "game/ov002_command_ids.h"

struct Raw { u32 value; };
/* DestructionEvent, but with every bit up to 31 written, as the code here needs. */
typedef struct {
    unsigned long copy : 9;
    unsigned long controller : 1;
    unsigned long slot : 4;
    unsigned long mode : 1;
    unsigned long unk15 : 1;
    unsigned long unk16 : 1;
    unsigned long unk17 : 1;
    unsigned long sourcePlayer : 1;
    unsigned long destination : 4;
    unsigned long unk23 : 1;
    unsigned long unk24 : 8;
} Event;
extern Ov002Slot gOv002_SavedBattleSlots[];
extern int Ov002_GetBattleCardIdBeforeAliases(Ov002Slot *slot);
extern int Card_IsToken(int id);
extern int Ov002_GoesToGrave(int arg0);
extern int Ov002_IsBattleCardEffectEnabled(Ov002BattleCard *card);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov002_021d9738(Event event, Ov002Slot *self, int arg2, u32 flags);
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
        Event event = {0};

        if (cardId == DARK_MAGICIAN_OF_CHAOS) {
            if (Ov002_IsBattleCardEffectEnabled(&gOv002_BattleSides[BATTLE.player ^ combatant]) != 0)
                toGrave = 0;
        }
        event.copy = copy;
        event.controller = player;
        event.slot = slot;
        event.mode = saved->battlePosition;
        event.unk17 = saved->faceUp;
        event.sourcePlayer = player;
        event.unk15 = 1;
        event.unk23 = 0;
        event.destination = toGrave ? GRAVE : REMOVED;
        Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_TRIBUTE_CARD),
                (u16)slot, (u16)event.destination, (u16)event.copy);
        func_ov002_021d9738(event, saved, 0, 0);
        if (Card_IsToken(cardId) == 0) Ov002_RecordEvent(0x1b, ((struct Raw *)&event)->value);
        if (toGrave) flags |= 0x1000000;
        Ov002_QueueDependentDepartures(saved, player, slot, flags);
        return 1;
    }
    return 0;
}
