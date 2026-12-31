/* The same code as in Europe; only the record of the match is 8 bytes shorter here. */
#include "../game/dwc_match_data.h"
#include "../game/dwc_peers.h"
#include "../game/peer_socket.h"
#include <nitro/os_format.h>

#include "../game/dwc_match.h"
#include "../game/datagrams.h"

extern int Dwc_FindFreeConnectionSlot(void);                   /* a free connection slot, or -1 */
extern struct Gt2Connection **Dwc_GetConnectionSlot(int slot); /* the slot's connection */
extern DwcConnectionInfo *Dwc_GetConnectionInfo(int slot); /* the slot's connection data */

/* Acts on the result of this console's connection to a peer. After a time-out it tries again, up to
 * five times; a duplicate address is ignored; any other failure gives the peer up. */
void DwcMatch_HandleOutgoingConnection(Gt2Connection *connection, int result, void *message,
                                       int size) {
    char profileText[12];
    char *address;
    int error;
    int slot;
    DwcConnectionInfo *info;
    Gt2Connection **connectionSlot;
    DwcMatchWork *work;
    DwcMatchWork *addressWork;
    DwcMatchWork *addressIndex;
    DwcMatchWork *portWork;
    DwcMatchWork *portIndex;

    if (!DWC_MATCH) {
        return;
    }
    if (DWC_MATCH->state != DWC_STATE_CONNECT && DWC_MATCH->state != DWC_STATE_ACCEPT_CONNECT) {
        return;
    }
    if (result != GT2_SUCCESS) {
        if (result == GT2_DUPLICATE_ADDRESS) {
            return;
        } else if (result == GT2_TIMED_OUT) {
            work = DWC_MATCH;
            work->connectRetries++;
            if (DWC_MATCH->connectRetries > 5) {
                DWC_MATCH->connectRetries = 0;
                work = DWC_MATCH;
                DwcMatch_RecoverPeerFailure(work->profileIds[DWC_MATCH->memberCount]);
                return;
            }
            OS_SNPrintf(profileText, sizeof(profileText), gDwcMatchNumberFormat,
                        DWC_MATCH->ownProfileId);
            work = DWC_MATCH;
            addressWork = DWC_MATCH;
            addressIndex = DWC_MATCH;
            portWork = DWC_MATCH;
            portIndex = DWC_MATCH;
            /* volatile: the two counts are read in this order in the original. */
            address = Gt2_FormatEndpoint(
                addressWork->connectAddresses[*(volatile unsigned char *)&addressIndex
                                                   ->memberCount],
                portWork->connectPorts[*(volatile unsigned char *)&portIndex->memberCount], 0);
            error = Gt2_ConnectToPeer(*work->socket, 0, address, profileText, -1, 5000,
                                      DWC_MATCH->connectionCallbacks, 0);
            if (error == GT2_OUT_OF_MEMORY) {
                DwcMatch_CheckConnectResult(error);
                return;
            }
            if (error == GT2_SUCCESS) {
                return;
            }
            work = DWC_MATCH;
            if (DwcMatch_RecoverPeerFailure(work->profileIds[DWC_MATCH->memberCount]) == 0) {
                return;
            }
        } else {
            work = DWC_MATCH;
            if (DwcMatch_RecoverPeerFailure(work->profileIds[DWC_MATCH->peerCount + 1]) == 0) {
                return;
            }
        }
    } else {
        slot = Dwc_FindFreeConnectionSlot();
        if (slot == -1) {
            DwcMatch_Fail(6, -87100);
            return;
        }
        connectionSlot = Dwc_GetConnectionSlot(slot);
        info = Dwc_GetConnectionInfo(slot);
        *connectionSlot = connection;
        work = DWC_MATCH;
        work->peerCount++;
        info->slot = slot;
        info->unk2 = 0;
        info->unk4 = 0;
        work = DWC_MATCH;
        info->playerId = work->playerIds[DWC_MATCH->peerCount];
        Gt2_SetConnectionData(connection, info);
        if (DWC_MATCH->state == DWC_STATE_ACCEPT_CONNECT) {
            DwcMatch_AdvancePeerSetup(0);
            return;
        }
        DwcMatch_AdvancePeerSetup(1);
    }
}
