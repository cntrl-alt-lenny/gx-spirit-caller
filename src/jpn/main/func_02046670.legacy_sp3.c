/* Differs from Europe: the error always has code 0. In Europe the code names the kind of network. */
#include "../game/dwc_connections.h"
#include "../game/dwc_session.h"

/* Runs the connection to the internet one step. If it is lost, sets error 8, closes the connection
 * and returns 1; else returns 0. */
int Dwc_HandleLinkLoss(void) {
    Dwc_StepConnection();
    if (Dwc_IsLinkLost() == 0) {
        return 0;
    }
    Dwc_SetError(8, 0);
    Dwc_CloseConnection();
    return 1;
}
