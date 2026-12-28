#include "../game/dwc_session.h"

extern void *DwcAp_GetWorkBlock(int sel);
extern unsigned int DwcAp_GetState(void);

/* Keeps an error number and the state it came in. */
void DwcAp_RecordError(int error) {
    DwcApContext *context = DwcAp_GetWorkBlock(1);

    context->error = error;
    context->state = DwcAp_GetState();
}
