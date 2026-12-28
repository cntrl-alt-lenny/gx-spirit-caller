/* Dwc_HandleGpError: an error of the presence connection, from the server or found on this side. All
 * but three codes count as a network error. */
#include "../game/dwc_session.h"

enum { GP_RESULT_NETWORK_ERROR = 3 };

extern int Dwc_CheckGpResult(int result);

void Dwc_HandleGpError(GpConnection **gp, void *reply, void *user) {
    GpError *error = reply;
    if (error->code == 0x603) {
        return;
    }
    if (error->code == 0x901) {
        return;
    }
    if (error->code == 0xb01) {
        return;
    }
    Dwc_CheckGpResult(GP_RESULT_NETWORK_ERROR);
}
