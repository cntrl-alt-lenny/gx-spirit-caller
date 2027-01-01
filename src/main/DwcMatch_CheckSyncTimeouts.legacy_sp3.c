#include "game/dwc_status.h"
#include <nitro/os_time.h>

#include "game/dwc_match.h"

/* Times out the sync states that finish a match. Returns 0 when the matching has failed. */
int DwcMatch_CheckSyncTimeouts(void) {
    unsigned long long elapsed;
    int i;

    if (DWC_MATCH->state == DWC_STATE_SYNC_ANSWERED || DWC_MATCH->state == DWC_STATE_SYNC ||
        DWC_MATCH->state == DWC_STATE_SYNC_END) {
        unsigned long long now = OS_GetTick();
        elapsed = DWC_TICKS_TO_MSEC(now - DWC_MATCH->controlTick);
    } else {
        return 1;
    }
    switch (DWC_MATCH->state) {
    case DWC_STATE_SYNC_ANSWERED:
        if (elapsed > 6000) {
            if (Dwc_GetSessionState() == DWC_SESSION_MATCHING && DWC_MATCH->pingRetries >= 5) {
                if (DwcMatch_RestartOrFail(DWC_MATCH->profileIds[0]) == 0) {
                    return 0;
                }
            } else {
                DWC_MATCH->pingRetries++;
                DwcMatch_SendControlData(DWC_MATCH->playerIds[0], DWC_CONTROL_SYNC_ACK);
            }
        }
        break;
    case DWC_STATE_SYNC:
        if (elapsed > 6000) {
            DWC_MATCH->syncRetries++;
            if (DWC_MATCH->syncRetries > 5) {
                if (DWC_MATCH->matchType == DWC_MATCH_ANYBODY ||
                    DWC_MATCH->matchType == DWC_MATCH_FRIENDS) {
                    DwcMatch_CloseAllPeers();
                    DwcMatch_CancelOrRestartMatch(1);
                } else {
                    if (DwcMatch_DropUnselectedPeers(DWC_MATCH->syncMask) == 0) {
                        return 0;
                    }
                    if (DWC_MATCH->peerCount != 0) {
                        DwcMatchWork *work;

                        DWC_MATCH->syncRetries = 0;
                        work = DWC_MATCH;
                        work->controlTick = OS_GetTick();
                    } else {
                        if (DwcMatch_RecoverPeerFailure(DWC_MATCH->subjectProfileId) == 0) {
                            return 0;
                        }
                    }
                }
            } else {
                for (i = 1; i <= DWC_MATCH->peerCount; i++) {
                    if (!(DWC_MATCH->syncMask & (1 << DWC_MATCH->playerIds[i]))) {
                        DwcMatch_SendControlData(DWC_MATCH->playerIds[i], DWC_CONTROL_SYNC);
                    }
                }
            }
        }
        break;
    case DWC_STATE_SYNC_END:
        if (elapsed > DWC_MATCH->latency) {
            DwcMatch_AdvancePeerSetup(DWC_SETUP_ALL_READY);
        }
        break;
    }
    return 1;
}
