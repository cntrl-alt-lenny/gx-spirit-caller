#include "../game/dwc_data.h"
#include "../game/dwc_match.h"

int DwcData_CanSendMessageType1(int a) {
    return DwcData_CanSendMessage(a, 1);
}
