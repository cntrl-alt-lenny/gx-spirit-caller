#include "../game/dwc_match.h"

DwcDataPlayer *DwcData_GetPlayerSlot(int idx) {
    return &gDwcDataWork->players[idx];
}
