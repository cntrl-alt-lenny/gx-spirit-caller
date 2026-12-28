#include "../game/dwc_match.h"

unsigned char DwcData_GetReceiveState(int playerId) {
    return gDwcDataWork->players[playerId].receiveState;
}
