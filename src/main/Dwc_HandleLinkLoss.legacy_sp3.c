#include "game/dwc_ap_scan.h"
#include "game/dwc_connections.h"
#include "game/dwc_session.h"

/* Runs the connection to the internet one step. If it is lost, sets an error that names the kind
 * of network (99 at most), closes the connection and returns 1; else returns 0. */
int Dwc_HandleLinkLoss(void) {
    unsigned int kind;

    Dwc_StepConnection();
    if (Dwc_IsLinkLost() != 0) {
        kind = DwcAp_GetSelectedKind();
        if (kind > 99) {
            kind = 99;
        }
        Dwc_SetError(8, -54000 - kind);
        Dwc_CloseConnection();
        return 1;
    }
    return 0;
}
