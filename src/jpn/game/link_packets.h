#ifndef GAME_LINK_PACKETS_H_
#define GAME_LINK_PACKETS_H_

extern void *Link_AllocMemory(int size, int alignment);
extern void Link_FreeMemory(void *p);
extern int Link_GetLocalPlayerId(void);
extern int Link_GetSignalStrength(void);
extern int Link_IsConnected(void);
extern int Link_ReadKind(void);
extern int Link_Receive(int channel, void *out);
extern int Link_Send(int channel, void *data, int size);
extern void Link_SetKind(int p);

#endif /* GAME_LINK_PACKETS_H_ */
