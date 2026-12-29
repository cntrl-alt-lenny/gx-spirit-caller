#ifndef GAME_GS_SOCKETS_H_
#define GAME_GS_SOCKETS_H_

#include "game/socket_address.h"

/* Manage network sockets, addresses and availability checks. */

extern int Gs_AcceptSocket(int a, unsigned char *b, int *c);
extern int Gs_CheckSocketResult(int result, int fallback);
extern int Gs_GetReceiveBufferSize(int socket);
extern int Gs_GetSendBufferSize(int socket);
extern int Gs_GetSocketError(int unused0);
extern int Gs_GetSocketOptionStub(int socket, int level, int option, void *value, int *size);
extern int Gs_IsPrivateIpv4Address(unsigned int *addr);
extern int Gs_IsSocketWritable(int sock);
extern int Gs_ListenOnSocket(int sock, int backlog);
extern int Gs_ParseAvailabilityReply(signed char *reply, int len, unsigned char *sender, int *out);
extern int Gs_PollAvailability(void);
extern int Gs_PollSocket(int fd, int *rd, int *wr, int *ex);
extern int Gs_ResolveAddress(char *name, int port, SocketAddress *address);
extern void Gs_SendAvailabilityQuery(void);
extern int Gs_SetReceiveBufferSize(int sock, int size);
extern int Gs_SetSendBufferSize(int sock, int size);
extern int Gs_SetSocketOptionStub(int unused0, int unused1, int unused2, void *unused3,
    int unused4);
extern void Gs_StartAvailabilityCheck(char *name);
extern int SOC_BindSocket(int socket, SocketAddress *address);
extern int SOC_CleanUpSockets(void);
extern int SOC_CloseSocket(int socket);
extern int SOC_Connect(int s, SocketAddress *sa);
extern unsigned int SOC_GetHostID(void);
extern int SOC_GetSockName(int handle, SocketAddress *out);
extern int SOC_InetAtoN(void *p, int *out);
extern char *SOC_InetNtoP(int family, const void *src, char *buf, unsigned int len);
extern int SOC_ListenOnSocket(int socket);
extern int SOC_OpenSocket(int family, int sel, int protocol);
extern int SOC_Poll(PollFd *fds, unsigned int n, long long timeout);
extern int SOC_SendBuffer(int sock, const void *buf, int len, int flags);
extern int SOC_SendTo(int sock, const void *buf, int len, int flags, SocketAddress *to);
extern int SOC_SetResolverAddresses(unsigned int *pa, unsigned int *pb);
extern int SOC_ShutDownSocket(int socket);
extern void SOC_U32to4U8(unsigned int v, unsigned char *dst);

#endif /* GAME_GS_SOCKETS_H_ */
