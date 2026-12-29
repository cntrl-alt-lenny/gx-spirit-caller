#ifndef GAME_SOCKET_SERVICE_H_
#define GAME_SOCKET_SERVICE_H_

#include "../game/sockets.h"

/* Set up sockets and their command queues, handle traffic and release sockets. */

extern void *AllocFunc_SOCL(unsigned int size);
extern void FreeFunc_SOCL(void *p);
extern int SOCL_CalmDown(void);
extern int SOCL_Cleanup(void);
extern int SOCL_Close(Socket *socket);
extern int SOCL_CloseAll(void);
extern int SOCL_Connect(Socket *socket, u16 port, unsigned int address);
extern int SOCL_GetStatus(Socket *socket);
extern int SOCL_InetAtoH(void *p);
extern int SOCL_IsClosed(int socket);
extern int SOCL_LinkIsOn(void);
extern int SOCL_Listen(Socket *socket);
extern int SOCL_SetResolver(int a, int b);
extern int SOCL_Shutdown(Socket *socket);
extern int SOCL_Startup(void *param0);
extern void SOCLi_AddSocketToList(Socket **head, Socket *new_node);
extern int SOCLi_CleanupCommandPacketQueue(void);
extern void SOCLi_CleanupSocket(Socket *p);
extern void SOCLi_DhcpTimeout(void);
extern void SOCLi_FreeCommandPipe(CommandPipe *pipe);
extern CommandPipe *SOCLi_GetCtrlPipe(Socket *socket);
extern const char *SOCLi_ReadCPSBuffer(Socket *socket, int *size, u16 *localPort, u16 *remotePort,
    int *remoteAddress);
extern int SOCLi_ReadCallBack(CommandPacket *packet);
extern void SOCLi_SetMyIP(void);
extern Socket **SOCLi_SocketGetNextPtr(Socket **head, Socket *target);
extern Socket **SOCLi_SocketUnregisterList(Socket **head, Socket *p);
extern int SOCLi_SocketUnregisterTrash(int arg);
extern int SOCLi_StartupCommandPacketQueue(int n);
extern void SOCLi_TrashSocket(void);
extern int SOC_Accept(Socket *socket, SocketAddress *from);
extern int SOC_Fcntl(Socket *socket, int action, int flags);
extern int SOC_ReceiveBuffer(Socket *socket, int buffer, int size, int flags);

#endif /* GAME_SOCKET_SERVICE_H_ */
