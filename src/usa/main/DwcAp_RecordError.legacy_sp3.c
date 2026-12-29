#include "../game/dwc_ap.h"
#include "../game/dwc_session.h"

/* Keeps an error number and the state it came in. */
void DwcAp_RecordError(int error) {
    DwcApContext *context = DwcAp_GetWorkBlock(1);

    context->error = error;
    context->state = DwcAp_GetState();
}
