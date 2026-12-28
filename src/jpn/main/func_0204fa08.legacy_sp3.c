#include "../game/dwc_match.h"

extern void DwcMatch_RecountPeers(void);

/* Takes the player at `index` out of the lists, which hold `count` players, and closes the gap.
 * Returns the player's profile id. */
int DwcMatch_RemovePeerAt(int index, int count) {
    int profileId;
    int i;

    if (!DwcMatch_GetWork()) {
        return 0;
    }
    profileId = DWC_MATCH->profileIds[index];
    DWC_MATCH->playerMask &= ~(1 << DWC_MATCH->playerIds[index]);
    DwcMatch_RecountPeers();
    if (index < count - 1) {
        for (i = 0; i < count - index - 1; i++) {
            DWC_MATCH->peerAddresses[index + i] = DWC_MATCH->peerAddresses[index + i + 1];
            DWC_MATCH->peerPorts[index + i] = DWC_MATCH->peerPorts[index + i + 1];
            DWC_MATCH->profileIds[index + i] = DWC_MATCH->profileIds[index + i + 1];
            DWC_MATCH->connectAddresses[index + i] = DWC_MATCH->connectAddresses[index + i + 1];
            DWC_MATCH->connectPorts[index + i] = DWC_MATCH->connectPorts[index + i + 1];
            DWC_MATCH->playerIds[index + i] = DWC_MATCH->playerIds[index + i + 1];
        }
    }
    if (count > 0) {
        DWC_MATCH->peerAddresses[count - 1] = 0;
        DWC_MATCH->peerPorts[count - 1] = 0;
        DWC_MATCH->profileIds[count - 1] = 0;
        DWC_MATCH->connectAddresses[count - 1] = 0;
        DWC_MATCH->connectPorts[count - 1] = 0;
        DWC_MATCH->playerIds[count - 1] = 0;
    }
    return profileId;
}
