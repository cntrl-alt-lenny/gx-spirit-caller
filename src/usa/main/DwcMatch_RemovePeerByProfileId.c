#include "../game/dwc_peers.h"
#include "../game/dwc_match.h"

int DwcMatch_RemovePeerByProfileId(int profileId, int count) {
    int i;
    if (DwcMatch_GetWork() == 0) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        if (profileId == DWC_MATCH->profileIds[i]) {
            DwcMatch_RemovePeerAt(i, count);
            return 1;
        }
    }
    return 0;
}
