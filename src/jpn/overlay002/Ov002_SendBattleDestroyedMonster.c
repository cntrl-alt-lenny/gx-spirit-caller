#include "../game/ov002_battle.h"

extern void Ov002_QueueCommand(u16 command, u16 first, u16 second, u16 third);
extern void Ov002_HandleSlotDepartureEffects(SlotDepartureEvent event, Ov002Slot *self, int arg2, unsigned int flags);
extern void Ov002_RecordEvent(int event, u32 details);
extern void Ov002_QueueDependentDepartures(Ov002Slot *self, int player, int slot, int flags);

/* The field slot has already been cleared. Use the saved monster for its effects. */
void Ov002_SendBattleDestroyedMonster(Ov002Slot *saved, u32 event) {
    /* The caller passes the raw word. Copying it into a local union changes the loads. */
    SlotDepartureEvent *details = (SlotDepartureEvent *)&event;
    int player = details->controller;
    int slot = details->slot;
    int opposingPlayers = details->sourcePlayer != player;
    int destination = details->destination;
    int toGrave = destination == GRAVE;
    int flags;

    if (saved->card.id == 0) {
        return;
    }
    if (slot >= MONSTER_SLOTS) {
        return;
    }
    Ov002_QueueCommand((u16)((player ? SECOND_PLAYER : 0) | DUEL_CMD_DESTROY_IN_BATTLE),
                        (u16)slot, (u16)destination, (u16)(opposingPlayers ? 1 : 0));
    Ov002_HandleSlotDepartureEffects(*details, saved, 0, 0);
    Ov002_RecordEvent(EVENT_DESTROYED, event);
    flags = 0x6;
    if (opposingPlayers) {
        flags |= 1;
    }
    if (toGrave) {
        flags |= 0x1000000;
    }
    Ov002_QueueDependentDepartures(saved, player, slot, flags);
}
