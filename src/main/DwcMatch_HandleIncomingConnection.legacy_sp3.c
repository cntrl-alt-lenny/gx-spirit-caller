#include "game/dwc_match.h"
#include "game/datagrams.h"

extern int Dwc_FindFreeConnectionSlot(void);                    /* a free connection slot, or -1 */
extern struct Gt2Connection **Dwc_GetConnectionSlot(int slot);             /* the slot's connection */
extern DwcConnectionInfo *Dwc_GetConnectionInfo(int slot); /* the slot's connection data */
extern unsigned int strtoul(const char *text, char **end, int base);
extern void Gt2_RejectAttempt(void *connection, char *message, int length);
extern int Gt2_AcceptAttempt(Gt2Connection *connection, Gt2Callbacks *callbacks);
extern char gDwcMatchInitStateRejectText[]; /* "Init state" */
extern char gDwcMatchServerFullReason[]; /* "Server full" */
extern char gDwcMatchUnknownAttemptText[]; /* "Unknown connect attempt" */

/* A peer asks for a GT2 connection. It is accepted from the expected address, or from another one
 * if the message holds the expected profile id. */
void DwcMatch_HandleIncomingConnection(Gt2Socket *socket, Gt2Connection *connection, int address,
                                       int port, int latency, void *message, int size) {
    int slot;
    DwcMatchWork *work;
    DwcMatchWork *other;
    int value;
    DwcConnectionInfo *info;
    Gt2Connection **held;

    if (!DWC_MATCH || DWC_MATCH->state != DWC_STATE_CONNECT || DWC_MATCH->isCancelling != 0) {
        Gt2_RejectAttempt(connection, gDwcMatchInitStateRejectText, -1);
        return;
    }
    slot = Dwc_FindFreeConnectionSlot();
    if (slot == -1) {
        Gt2_RejectAttempt(connection, gDwcMatchServerFullReason, -1);
        DwcMatch_Fail(6, -87100);
        return;
    }
    work = DWC_MATCH;
    if (address != work->connectAddresses[DWC_MATCH->peerCount] ||
        (work = DWC_MATCH, port != work->connectPorts[DWC_MATCH->peerCount])) {
        if (*(unsigned char *)message != 0 &&
            (value = strtoul(message, 0, 10), other = DWC_MATCH,
             value == other->profileIds[DWC_MATCH->peerCount])) {
            work = DWC_MATCH;
            work->connectAddresses[DWC_MATCH->peerCount] = address;
            work = DWC_MATCH;
            work->connectPorts[DWC_MATCH->peerCount] = port;
        } else {
            Gt2_RejectAttempt(connection, gDwcMatchUnknownAttemptText, -1);
            return;
        }
    }
    work = DWC_MATCH;
    work->connectWaitTick = 0;
    if (!Gt2_AcceptAttempt(connection, DWC_MATCH->connectionCallbacks)) {
        DwcMatch_Fail(6, -80410);
        return;
    }
    DwcMatch_ClearPendingCommand();
    if (DWC_MATCH->peerCount == 0) {
        value = latency >> 1;
        if (value >= 0xffff) value = 0xffff;
        DWC_MATCH->latency = value;
    }
    held = Dwc_GetConnectionSlot(slot);
    info = Dwc_GetConnectionInfo(slot);
    *held = connection;
    work = DWC_MATCH;
    work->peerCount++;
    info->slot = slot;
    work = DWC_MATCH;
    info->playerId = work->playerIds[DWC_MATCH->peerCount - 1];
    info->unk2 = 0;
    info->unk4 = 0;
    Gt2_SetConnectionData(connection, info);
    DwcMatch_AdvancePeerSetup(2);
}
