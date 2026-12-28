/* DwcMatch_HandleNatResult: the try to get through the routers to another console has ended. If it
 * worked, one side connects to the address that was found and the other waits for that. If not, try
 * once more or give up on this player. */
#include "../game/dwc_session.h"
#include "../game/datagrams.h"
#include <nitro/os_format.h>
#include <nitro/os_time.h>

/* DwcMatch_CheckConnectResult reports result 1 as DWC_ERROR_FATAL. */
enum { CONNECT_TIMEOUT = 5000, CONNECT_FATAL = 1 };
/* From DwcMatch_CheckNatFailureCode */
enum { NAT_FAILED = 1, NAT_FAILED_TRY_AGAIN = 2 };

/* The port comes in network order. */
#define SWAP_BYTES(value) ((((value) >> 8) & 0xff) | (((value) << 8) & 0xff00))

extern char gDwcMatchNumberFormat[];        /* "%u" */

extern void DwcMatch_SetState(int state);
extern int DwcMatch_HandleNatFailure(int isNoMatter);
extern int DwcMatch_CheckConnectResult(int result);
extern int DwcMatch_CheckNatFailureCode(int result);
extern int DwcMatch_CheckNatResult(int result);
extern int DwcMatch_RestartOrFail(int unused);
extern int DwcMatch_RecoverPeerFailure(int profileId);
extern int DwcMatch_StartNatNegotiation(struct DwcMatchNat *nat); /* a DwcNatPeer */
extern char *Gt2_FormatEndpoint(unsigned int address, int port, char *text);

void DwcMatch_HandleNatResult(int result, int unused, DwcNatAddress *found, DwcNatPeer *nat) {
    int index;
    char profileText[12];
    DwcMatchWork *work;

    if (DWC_MATCH->state != DWC_MATCH_STATE_NAT
        && DWC_MATCH->state != DWC_MATCH_STATE_HOST_NAT) {
        return;
    }
    if (nat == 0) {
        return;
    }
    if (result == 0) {
        nat->cookie = 0;
        DWC_MATCH->numPlayers++;
        index = DWC_MATCH->numPlayers;
        if (nat->side != 0) {
            unsigned short port;
            DwcMatchWork *peers;
            char *endpoint;
            int connectResult;

            DWC_MATCH->connectAddresses[index] = found->address;
            port = found->port;
            DWC_MATCH->connectPorts[index] = SWAP_BYTES(port);
            DWC_MATCH->natRepeats = 0;
            DWC_MATCH->natCookie = 0;
            DWC_MATCH->natTick = 0;
            if (DWC_MATCH->state == DWC_MATCH_STATE_HOST_NAT) {
                DwcMatch_SetState(DWC_MATCH_STATE_HOST_CONNECT);
            } else {
                DwcMatch_SetState(DWC_MATCH_STATE_CONNECT);
            }
            DWC_MATCH->connectRetries = 0;
            OS_SNPrintf(profileText, sizeof(profileText), gDwcMatchNumberFormat,
                        DWC_MATCH->profileId);
            work = DwcMatch_GetWork();
            peers = DwcMatch_GetWork();
            endpoint = Gt2_FormatEndpoint(peers->connectAddresses[index],
                                          DWC_MATCH->connectPorts[index], 0);
            connectResult = Gt2_ConnectToPeer(*work->socket, 0, endpoint, profileText, -1,
                                              CONNECT_TIMEOUT,
                                              DWC_MATCH->socketCallbacks, 0);
            if (connectResult == CONNECT_FATAL) {
                DwcMatch_CheckConnectResult(connectResult);
                return;
            }
            if (connectResult == 0) {
                return;
            }
            if (DwcMatch_RecoverPeerFailure(DWC_MATCH->peerIds[index]) == 0) {
                return;
            }
        } else {
            if (found != 0) {
                unsigned short port;

                index = index - 1;
                DWC_MATCH->connectAddresses[index] = found->address;
                port = found->port;
                DWC_MATCH->connectPorts[index] = SWAP_BYTES(port);
            }
            work = DwcMatch_GetWork();
            work->connectTick = OS_GetTick();
            DwcMatch_SetState(DWC_MATCH_STATE_CONNECT);
        }
    } else {
        int failure;

        if (nat->cookie == 0) {
            return;
        }
        failure = DwcMatch_CheckNatFailureCode(result);
        if (failure != NAT_FAILED_TRY_AGAIN && failure != NAT_FAILED) {
            return;
        }
        if (nat->side == 0) {
            if (failure == NAT_FAILED
                || (failure == NAT_FAILED_TRY_AGAIN && nat->retries >= 1)) {
                nat->cookie = 0;
                if (DwcMatch_HandleNatFailure(0) == 0) {
                    return;
                }
                work = DwcMatch_GetWork();
                if (DwcMatch_RestartOrFail(work->peerIds[DWC_MATCH->peerCount]) == 0) {
                    return;
                }
            } else {
                nat->retries++;
                if (DwcMatch_CheckNatResult(DwcMatch_StartNatNegotiation(nat)) == 0) {
                    return;
                }
            }
        } else {
            work = DwcMatch_GetWork();
            work->natTick = OS_GetTick();
            if (failure == NAT_FAILED
                || (failure == NAT_FAILED_TRY_AGAIN && DWC_MATCH->natRepeats >= 1)) {
                nat->cookie = 0;
                if (DWC_MATCH->type == DWC_MATCH_JOIN
                    || DWC_MATCH->type == DWC_MATCH_HOST) {
                    if (DwcMatch_HandleNatFailure(1) == 0) {
                        return;
                    }
                } else {
                    if (DwcMatch_HandleNatFailure(0) == 0) {
                        return;
                    }
                }
                DWC_MATCH->natRepeats = 0;
                DWC_MATCH->natCookie = 0;
                DWC_MATCH->natTick = 0;
                work = DwcMatch_GetWork();
                if (DwcMatch_RecoverPeerFailure(work->peerIds[DWC_MATCH->peerCount + 1]) == 0) {
                    return;
                }
            }
        }
    }
}
