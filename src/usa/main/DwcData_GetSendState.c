#include "../game/dwc_match.h"

unsigned char DwcData_GetSendState(int playerId) {
    return gDwcDataWork->players[playerId].sendState;
}
