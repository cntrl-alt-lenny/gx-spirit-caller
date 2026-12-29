#include "../game/dwc_data.h"
#include "../game/dwc_status.h"
#include "../game/dwc_match.h"

extern int Dwc_IsPlayerConnected(int playerId);
extern int Dwc_HasPlayerConnection(int playerId);

int DwcData_CanSendMessage(int playerId, int type) {
    if (Dwc_HasError() || (type == DWC_MESSAGE_GAME && !Dwc_IsPlayerConnected(playerId)) ||
        !Dwc_HasPlayerConnection(playerId)) {
        return 0;
    }
    if (DwcData_GetSendState(playerId) == 1) {
        return 0;
    }
    return DwcData_GetSendSpace(playerId) >= DwcData_GetRequiredSendSpace(type);
}
