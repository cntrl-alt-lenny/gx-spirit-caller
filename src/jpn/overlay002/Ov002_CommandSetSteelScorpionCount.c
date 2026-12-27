#include "../game/ov002_command.h"
#include "game/card_ids.h"

extern int Ov002_GetLowestSteelScorpionValue(int arg0, int arg1);
extern void Ov002_RemoveEffectsById(int index, int effectId, int removeAll);
extern void Ov002_AppendSlotEffect(int player, int slot, int kindAndParameter, int pair, int value);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

/* Attackers 0x112f and 0x1135 also request this effect with an initial count of 5. */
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
        Ov002_StartScreenCommand(0x26, side, slot, count);
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x26) == 0) {
            COMMAND_QUEUE.active = 0;
        }
        break;
    }
}
