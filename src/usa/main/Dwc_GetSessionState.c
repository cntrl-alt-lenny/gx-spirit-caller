#include "../game/dwc_status.h"
#include "../game/dwc_session.h"

int Dwc_GetSessionState(void) {
    return gDwcControl ? gDwcControl->state : 0;
}
