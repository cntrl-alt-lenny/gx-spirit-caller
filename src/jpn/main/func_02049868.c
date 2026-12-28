/* DwcMatch_SetState: set the state of the match part (all values: DWC_STATE_ in
 * game/dwc_match.h). */
#include "../game/dwc_session.h"

extern DwcMatchWork *gDwcMatchWork;

void DwcMatch_SetState(int state) {
    gDwcMatchWork->state = state;
}
