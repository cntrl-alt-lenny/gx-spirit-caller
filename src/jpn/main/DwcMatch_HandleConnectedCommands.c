#include "../game/dwc_status.h"
#include <nitro/os_time.h>

#include "../game/dwc_match.h"

/* Handles the three drop-a-player commands from `profileId`. `value` is the profile id of the
 * player to drop; only DWC_CMD_DROP_PEER carries it. Returns 0 when the matching has failed. */
int DwcMatch_HandleConnectedCommands(int profileId, int command, int value) {
    if (Dwc_GetSessionState() != DWC_SESSION_MATCHED) {
        return 1;
    }
    switch (command) {
    case DWC_CMD_DROP_PEER:
        if (DWC_MATCH->state != DWC_STATE_DROPPING) {
            DwcMatch_SetState(DWC_STATE_DROPPING);
            DwcMatch_ClosePlayerConnection(value);
        }
        if (DwcMatch_SendTimedPeerCommand(profileId, DWC_CMD_DROP_PEER_ACK) == 0) {
            return 0;
        }
        break;
    case DWC_CMD_DROP_PEER_ACK:
        if (DWC_MATCH->state == DWC_STATE_DROP_PEERS) {
            unsigned long long now = OS_GetTick();
            /* The wait in DWC_STATE_DROP_DONE is the longest one-way time beyond 300 ms. */
            if ((DWC_TICKS_TO_MSEC(now - DWC_MATCH->commandTick) >> 1) > 300) {
                unsigned long long elapsed =
                    (DWC_TICKS_TO_MSEC(now - DWC_MATCH->commandTick) >> 1) - 300;
                if (elapsed > DWC_MATCH->dropWait) {
                    DWC_MATCH->dropWait = elapsed;
                }
            }
            {
                int playerId = DwcMatch_FindPlayerId(profileId, 0);
                if (playerId != 0xff) {
                    DWC_MATCH->dropMask |= 1 << playerId;
                }
            }
            {
                int mask = DwcMatch_GetPeerMask(1);
                if (mask == DWC_MATCH->dropMask) {
                    int i;

                    for (i = 1; i <= DWC_MATCH->peerCount; i++) {
                        if (DwcMatch_SendTimedPeerCommand(DWC_MATCH->profileIds[i],
                                                          DWC_CMD_DROP_PEER_END) == 0) {
                            return 0;
                        }
                    }
                    DwcMatch_SetState(DWC_STATE_DROP_DONE);
                }
            }
        } else {
            if (DwcMatch_SendTimedPeerCommand(profileId, DWC_CMD_DROP_PEER_END) == 0) {
                return 0;
            }
        }
        break;
    case DWC_CMD_DROP_PEER_END:
        if (DWC_MATCH->state == DWC_STATE_DROPPING) {
            DwcMatch_CancelOrRestartMatch(2);
        }
        break;
    }
    return 1;
}
