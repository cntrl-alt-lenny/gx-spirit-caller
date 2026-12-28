#include <nitro/mi.h>

#include "../game/dwc_match.h"

/* Fills in DwcMatchWork.move: the new host, then the players of its group. `values` holds their
 * number and their profile ids. */
void DwcMatch_StoreSenderIdList(unsigned int hostProfileId, unsigned int *values) {
    int count = values[0] + 2;

    if ((unsigned int)count > 2) {
        int others = count - 2;
        int *profileIds = &DWC_MATCH->move.profileIds[1];

        Copy32(&values[1], profileIds, others * sizeof(int));
    }
    DWC_MATCH->move.count = count - 1;
    DWC_MATCH->move.profileIds[0] = hostProfileId;
}
