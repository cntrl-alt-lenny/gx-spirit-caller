/* Dwc_SetClosedCallback: set the function to call when the connection to a player was closed. */
#include "../game/dwc_connections.h"
#include "../game/dwc_session.h"

int Dwc_SetClosedCallback(DwcClosedCallback callback, int arg) {
    if (!gDwcControl) {
        return 0;
    }
    gDwcControl->closedCallback = callback;
    gDwcControl->closedArg = arg;
    return 1;
}
