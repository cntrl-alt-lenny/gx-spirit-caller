#include "game/ov002_slot_stats.h"

/* The monster type of the card in the slot with every lasting effect applied (-1: none left out). */
int Ov002_GetSlotType(int player, int slot) {
    return Ov002_GetSlotTypeExceptSerial(player, slot, -1);
}
