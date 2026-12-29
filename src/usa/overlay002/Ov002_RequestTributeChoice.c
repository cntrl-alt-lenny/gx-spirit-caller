#include "game/types.h"
#include "../game/ov002_request.h"

/* The low byte is the count. Zero returns a location without paying a tribute. */
void Ov002_RequestTributeChoice(int player, u16 excludedLocation, int options) {
    Ov002_StartPlayerRequest(player, 9, excludedLocation, (u16)options);
}
