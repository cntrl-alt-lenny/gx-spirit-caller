#ifndef GAME_DWC_NAT_H_
#define GAME_DWC_NAT_H_

#include "game/socket_address.h"

/* The NAT negotiation with one peer: a try to get through the routers to another console. */
typedef struct DwcMatchNat {
    unsigned char clientIndex;  /* 0x0: 1: this console opens the connection, 0: it waits */
    unsigned char retries;      /* 0x1 */
    unsigned short port;        /* 0x2: of the peer's server entry */
    unsigned int address;       /* 0x4 */
    unsigned int cookie;        /* 0x8: the number both sides give the server; 0: none is running */
} DwcMatchNat;                  /* 0xc bytes */

/* Where to reach a peer, as DwcMatch_HandleNatResult gets it. */
typedef SocketAddress DwcNatAddress; /* 8 bytes */

int DwcMatch_StartNatNegotiation(DwcMatchNat *nat);
void DwcMatch_HandleNatResult(int result, int unused, DwcNatAddress *found, DwcMatchNat *nat);

#endif /* GAME_DWC_NAT_H_ */
