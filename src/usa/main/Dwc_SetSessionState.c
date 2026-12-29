/* Save the previous state before installing the new one. */

#include "../game/dwc_session.h"

void Dwc_SetSessionState(int state) {
    DwcSession *session = gDwcControl;
    session->previousState = session->state;
    gDwcControl->state = state;
}
