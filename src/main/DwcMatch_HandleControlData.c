#include "game/dwc_match.h"

/* Complete peer synchronisation. SYNC gives the receiver's index, player ID and whether it
 * joined last. SYNC_ACK gives the client's latency. */
void DwcMatch_HandleControlData(int playerId, int kind, unsigned char *data) {
    int index;
    int latency;
    int mask;
    int i;
    DwcMatchWork *work;

    switch (kind) {
    case DWC_CONTROL_SYNC:
        if (DWC_MATCH->state == DWC_STATE_WAIT_HOST) {
            if (data[0] == 1) {
                DWC_MATCH->subjectProfileId = 0;
            }
            index = data[1];
            DWC_MATCH->playerIds[index] = data[2];
            work = DWC_MATCH;
            work->profileIds[index] = DWC_MATCH->ownProfileId;
            if (DWC_MATCH->matchType == DWC_MATCH_ANYBODY ||
                DWC_MATCH->matchType == DWC_MATCH_FRIENDS) {
                work = DWC_MATCH;
                work->maxMembers = DWC_MATCH->peerCount;
            }
            DWC_MATCH->pingRetries = 0;
            DwcMatch_SetState(DWC_STATE_SYNC_ANSWERED);
        }
        DwcMatch_SendControlData(playerId, DWC_CONTROL_SYNC_ACK);
        break;
    case DWC_CONTROL_SYNC_ACK:
        if (DWC_MATCH->state == DWC_STATE_SYNC) {
            DWC_MATCH->syncMask |= 1 << playerId;
            latency = data[0] | (data[1] << 8);
            if (latency > DWC_MATCH->latency) {
                DWC_MATCH->latency = latency;
            }
            mask = DwcMatch_GetPeerMask(0);
            if (mask != DWC_MATCH->syncMask) {
                return;
            }
            for (i = 1; i <= DWC_MATCH->peerCount; i++) {
                DwcMatch_SendControlData(DWC_MATCH->playerIds[i], DWC_CONTROL_SYNC_END);
            }
            DwcMatch_SetState(DWC_STATE_SYNC_END);
        } else {
            DwcMatch_SendControlData(playerId, DWC_CONTROL_SYNC_END);
        }
        break;
    case DWC_CONTROL_SYNC_END:
        if (DWC_MATCH->state != DWC_STATE_SYNC_ANSWERED) {
            return;
        }
        DwcMatch_AdvancePeerSetup(DWC_SETUP_ALL_READY);
        break;
    }
}
