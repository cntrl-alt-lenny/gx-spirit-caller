#include "../game/dwc_data.h"
#include "../game/dwc_match.h"

void DwcData_ResetPlayerSlot(int playerId) {
    if (gDwcDataWork == 0) {
        return;
    }
    gDwcDataWork->players[playerId].sentLength = 0;
    gDwcDataWork->players[playerId].receivedLength = 0;
    gDwcDataWork->players[playerId].sendLength = 0;
    gDwcDataWork->players[playerId].messageLength = 0;
    gDwcDataWork->players[playerId].sendState = 0;
    if (gDwcDataWork->players[playerId].receiveState != DWC_DATA_NO_BUFFER) {
        gDwcDataWork->players[playerId].receiveState = DWC_DATA_WAIT_HEADER;
    }
    gDwcDataWork->players[playerId].messageType = 0;
}
