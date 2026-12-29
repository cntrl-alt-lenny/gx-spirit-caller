#include "../game/dwc_account.h"
#include "../game/dwc_session.h"


void Dwc_InspectLoginIds(DwcUserData *userData) {
    Dwc_InspectRecord(userData, &userData->tempLoginId);
    Dwc_InspectRecord(userData, &userData->loginId);
}
