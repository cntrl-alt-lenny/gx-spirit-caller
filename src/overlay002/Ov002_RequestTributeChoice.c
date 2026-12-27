#include "game/types.h"

extern void Ov002_StartPlayerRequest(int player, int kind, u16 first, u16 second);

/* The low byte is the count. Zero returns a location without paying a tribute. */
void Ov002_RequestTributeChoice(int player, u16 excludedLocation, int options) {
    Ov002_StartPlayerRequest(player, 9, excludedLocation, (u16)options);
}
