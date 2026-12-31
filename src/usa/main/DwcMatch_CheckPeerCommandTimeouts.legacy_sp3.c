#include <nitro/os_time.h>

#include "../game/dwc_match.h"

/* Times out the drop-a-player states. A client repeats its answer every 6 s, without a limit. The
 * host repeats the command to the silent peers every 6 s and gives up on them after five times.
 * Returns 0 when the matching has failed. */
int DwcMatch_CheckPeerCommandTimeouts(void) {
    unsigned long long elapsed;

    if (DWC_MATCH->state == DWC_STATE_DROPPING || DWC_MATCH->state == DWC_STATE_DROP_PEERS ||
        DWC_MATCH->state == DWC_STATE_DROP_DONE) {
        unsigned long long now = OS_GetTick();
        elapsed = DWC_TICKS_TO_MSEC(now - DWC_MATCH->commandTick);
    } else {
        return 1;
    }
    switch (DWC_MATCH->state) {
    case DWC_STATE_DROPPING:
        if (elapsed > 6000) {
            if (DwcMatch_SendTimedPeerCommand(DWC_MATCH->profileIds[0],
                                              DWC_CMD_DROP_PEER_ACK) == 0) {
                return 0;
            }
        }
        break;
    case DWC_STATE_DROP_PEERS:
        if (elapsed > 6000) {
            DWC_MATCH->dropRetries++;
            if (DWC_MATCH->dropRetries > 5) {
                if (DwcMatch_DropUnselectedPeers(DWC_MATCH->dropMask) == 0) {
                    return 0;
                }
                if (DWC_MATCH->peerCount != 0) {
                    DWC_MATCH->dropRetries = 0;
                    {
                        DwcMatchWork *work = DWC_MATCH;
                        work->commandTick = OS_GetTick();
                    }
                } else {
                    DwcMatch_CancelOrRestartMatch(2);
                }
            } else {
                int i;

                for (i = 1; i <= DWC_MATCH->peerCount; i++) {
                    if (!(DWC_MATCH->dropMask & (1 << DWC_MATCH->playerIds[i]))) {
                        if (DwcMatch_SendTimedPeerCommand(DWC_MATCH->profileIds[i],
                                                          DWC_CMD_DROP_PEER) == 0) {
                            return 0;
                        }
                    }
                }
            }
        }
        break;
    case DWC_STATE_DROP_DONE:
        if (elapsed > DWC_MATCH->dropWait) {
            DwcMatch_CancelOrRestartMatch(2);
        }
        break;
    }
    return 1;
}
