#ifndef GAME_NAT_SESSION_H_
#define GAME_NAT_SESSION_H_

#include "../game/datagrams.h"
#include "game/gs_registration.h"

/* Set up NAT negotiation and handle its replies. */

extern void GsNat_AcknowledgeResult(GsNatNegotiation *negotiation, SocketAddress *from);
extern unsigned int GsNat_ChooseLocalAddress(void);
extern void GsNat_CloseEntrySocket(void *item);
extern void GsNat_DispatchPacket(unsigned char *p, int len, int arg);
extern void GsNat_FreeNegotiations(void);
extern void GsNat_HandleNegotiationResult(GsNatNegotiation *negotiation, GsNatPacket *packet,
    SocketAddress *from);
extern void GsNat_HandlePacketTypes1And2(GsNatNegotiation *negotiation, RegistrationHeader *packet,
    SocketAddress *from);
extern void GsNat_HandlePeerPacket(GsNatNegotiation *negotiation, GsNatPacket *packet,
    SocketAddress *from);
extern int GsNat_HasPacketMarker(const unsigned char *arg);
extern void GsNat_RemoveNegotiation(void *key);
extern void GsNat_SendInitialPackets(GsNatNegotiation *negotiation);
extern int GsNat_StartNegotiation(int gameSocket, int cookie, int clientIndex, int progress,
    int completed, int user);
extern void GsNat_UpdateNegotiation(GsNatNegotiation *negotiation);
extern void GsNat_UpdateNegotiations(void);

#endif /* GAME_NAT_SESSION_H_ */
