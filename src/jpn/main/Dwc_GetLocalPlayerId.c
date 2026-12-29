/* The fallback for a missing session is player zero. */

#include "../game/dwc_status.h"
#include "../game/dwc_session.h"

int Dwc_GetLocalPlayerId(void) {
    return gDwcControl ? gDwcControl->playerId : 0;
}
