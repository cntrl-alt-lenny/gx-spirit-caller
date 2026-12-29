#include "../game/dwc_data.h"
#include "../game/dwc_match.h"

int DwcData_CanSendReliableGameMessage(int playerId) {
    return DwcData_CanSendMessage(playerId, 1);
}
