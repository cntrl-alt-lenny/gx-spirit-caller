#include "../game/ov002_command.h"
#include "game/ov002_screen.h"
#include "game/card_ids.h"

extern int Ov002_GetLowestSteelScorpionValue(int player, int slot);
extern void Ov002_RemoveEffectsById(int index, int effectId, int removeAll);
extern void Ov002_AppendSlotEffect(int player, int slot, int kindAndParameter, int pair, int value);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

/* A is the slot and B the new count; a lower count already on the monster is kept. Battles queue 5
 * (attackers 0x112f, 0x1135) or 3 (attacked Steel Scorpion); the End Phase queues one less. */
void Ov002_CommandSetSteelScorpionCount(void) {
    int slot;
    int side = COMMAND_PLAYER;

    slot = COMMAND.a;
    int previous = Ov002_GetLowestSteelScorpionValue(side, slot);
    int count = (previous == 0 || previous > COMMAND.b) ? COMMAND.b : previous;
    if (SLOT(side, slot).card.id == 0) {
        COMMAND_QUEUE.active = 0;
        return;
    }
    switch (COMMAND_QUEUE.step) {
    case 0:
        Ov002_RemoveEffectsById(SLOT(side, slot).chain, STEEL_SCORPION, 1);
        Ov002_AppendSlotEffect(side, slot, 3, STEEL_SCORPION, count);
        Ov002_StartScreenCommand(SCREEN_STEEL_SCORPION, side, slot, count);
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(SCREEN_STEEL_SCORPION) == 0) {
            COMMAND_QUEUE.active = 0;
        }
        break;
    }
}
