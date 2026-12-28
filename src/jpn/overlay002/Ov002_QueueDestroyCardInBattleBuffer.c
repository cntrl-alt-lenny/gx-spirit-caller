#include "game/card_ids.h"
#include "game/ov002_areas.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "game/ov002_command_ids.h"

/* The destruction event; the same word as DestructionEvent, with bit 23 written on its own. */
typedef struct {
    unsigned long copy : 9;
    unsigned long controller : 1;
    unsigned long slot : 4;
    unsigned long mode : 1;
    unsigned long one : 1;
    unsigned long gap : 1;
    unsigned long faceUp : 1;
    unsigned long sourcePlayer : 1; /* the player of the effect */
    unsigned long destination : 4;
    unsigned long zero : 1;
    unsigned long high : 8;
} Event;

/* Flags of Ov002_QueueDependentDepartures. */
enum { DEPART_BY_OTHER_PLAYER = 1, DEPART_BY_DESTRUCTION = 2, DEPART_TO_GRAVE = 0x1000000 };
enum { RECORDED_DESTRUCTION = 27 };

extern Ov002Slot gOv002_SavedBattleSlots[];
extern int Ov002_GetBattleCardIdBeforeAliases(Ov002Slot *slot);
extern int Card_IsToken(int id);
extern int Ov002_GoesToGrave(int copy);
extern int Ov002_IsBattleCardEffectEnabled(Ov002BattleCard *battleCard);
extern int Ov002_IsSlotUnaffectedByEffect(Ov002Effect *effect, int player, int slot);
extern void Ov002_QueueCommand(u16 command, u16 a1, u16 a2, u16 a3);
extern void func_ov002_021d9738(Event event, Ov002Slot *saved, int arg2, unsigned int flags);
extern void Ov002_RecordEvent(int event, u32 details);
extern void Ov002_QueueDependentDepartures(Ov002Slot *saved, int player, int slot, int flags);

/* Queues the destruction of the attacker (battleSide 0) or the target (1), from the slot saved for the
 * battle. Returns 0 when the card is not there or is not affected. */
int Ov002_QueueDestroyCardInBattleBuffer(Ov002Effect *effect, int battleSide) {
    int player = battleSide == 0 ? BATTLE.player : BATTLE.other;
    int slot = battleSide == 0 ? BATTLE.slot : BATTLE.otherSlot;
    Ov002Slot *saved = &gOv002_SavedBattleSlots[battleSide];
    int id = Ov002_GetBattleCardIdBeforeAliases(saved);
    int copy = COPY(saved->card);

    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) return 0;
    if (id != 0) {
        int flags = DEPART_BY_DESTRUCTION;
        int toGrave = !Ov002_GoesToGrave(copy) == 0 && Card_IsToken(id) == 0;
        int byOther = effect->player != player;
        Event event = {0};

        if (id == DARK_MAGICIAN_OF_CHAOS) {
            if (Ov002_IsBattleCardEffectEnabled(&gOv002_BattleSides[BATTLE.player ^ battleSide]) != 0) {
                toGrave = 0;
            }
        }
        event.copy = copy;
        event.controller = player;
        event.slot = slot;
        event.mode = saved->battlePosition;
        event.faceUp = saved->faceUp;
        event.sourcePlayer = player ^ byOther;
        event.one = 1;
        event.zero = 0;
        event.destination = (toGrave != 0) ? GRAVE : REMOVED;
        if (byOther) flags |= DEPART_BY_OTHER_PLAYER;
        Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_DESTROY_CARD),
                (u16)((slot & 0xff) | 0xff00),
                (u16)((unsigned char)event.destination | ((unsigned char)((unsigned char)(byOther & 0xf) |
                        ((unsigned char)(event.zero & 0xf) << 4)) << 8)),
                (u16)event.copy);
        func_ov002_021d9738(event, saved, 0, 0);
        if (Card_IsToken(id) == 0) Ov002_RecordEvent(RECORDED_DESTRUCTION, *(u32 *)&event);
        if (toGrave) flags |= DEPART_TO_GRAVE;
        Ov002_QueueDependentDepartures(saved, player, slot, flags);
        return 1;
    }
    return 0;
}
