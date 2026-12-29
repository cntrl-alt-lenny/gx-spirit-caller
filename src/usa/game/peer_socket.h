#ifndef GAME_PEER_SOCKET_H_
#define GAME_PEER_SOCKET_H_

#include "../game/datagrams.h"

/* Accept peer connections, process datagrams and report socket endpoints. */

extern void GsReport_CollectLocalAddresses(void);
extern void GsReport_StopReporting(GsReport *report);
extern int Gt2_AcceptAttempt(Gt2Connection *connection, Gt2Callbacks *callbacks);
extern int Gt2_AcceptConnection(Gt2Connection *o, Gt2Callbacks *src);
extern void *Gt2_AllocConnection(void);
extern int Gt2_AllocateBuffer(char *storage, int size);
extern int Gt2_CheckAuthReply(const unsigned char *a, const unsigned char *b);
extern int Gt2_CheckBlockParity(unsigned char *s);
extern void Gt2_CloseConnectionNow(Gt2Connection *connection);
extern void Gt2_CloseSocket(Gt2Socket *socket);
extern void Gt2_CloseTableEntry(void *entry, void *arg);
extern char *Gt2_FormatEndpoint(unsigned int addr, int port, char *buf);
extern void Gt2_FreeConnectionElement(void *item);
extern unsigned short Gt2_GetLocalPort(void *socket);
extern int Gt2_GetSocketHandle(void *p);
extern int Gt2_HandleAck(Gt2Connection *connection, unsigned char *data, int size);
extern int Gt2_HandleControlMessage(Gt2Connection *connection, int type, unsigned char *packet,
    int size);
extern int Gt2_HandleTimeReply(Gt2Connection *self, unsigned char *message, int len);
extern int Gt2_NotifyPingTime(Gt2Connection *self, int roundTripMs);
extern void Gt2_ProcessClosedConnections(Gt2Socket *socket);
extern int Gt2_ReceiveDatagrams(Gt2Socket *socket);
extern void Gt2_RejectAttempt(void *p,char *message, int length);
extern int Gt2_SendReliableData(Gt2Connection *connection, void *data, int len);
extern int Gt2_UpdateConnections(Gt2Socket *socket);
extern void Gt2_UpdateSocket(Gt2Socket *socket);
extern void Gt2_WriteBigEndian16(char *p, int idx, int hw);

#endif /* GAME_PEER_SOCKET_H_ */
