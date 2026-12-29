#ifndef GAME_DWC_DATA_H_
#define GAME_DWC_DATA_H_

/* Set up peer buffers, handle incoming messages and send data. */

extern int DwcData_BeginReliableSend(int type, int playerId, void *data, int size);
extern void DwcData_CallPingCallback(void *connection, int latency);
extern int DwcData_CanSendReliableGameMessage(int playerId);
extern void DwcData_ClearWorkPointer(void);
extern int DwcData_GetMessageType(void *message);
extern int DwcData_GetRequiredSendSpace(int kind);
extern void DwcData_HandleMessageHeader(int playerId, void *message, int size);
extern void DwcData_HandleReceived(void *connection, void *data, int size, int isReliable);
extern void DwcData_InitTransfers(void *transfers);
/* Return the player mask with failed sends removed. */
extern unsigned int DwcData_ProcessRemotePlayerMask(unsigned int mask, void *data, int size);
extern void DwcData_ReceivePlayerData(void *connection, void *data, int size);
extern void DwcData_ReceiveReliableData(void *connection, void *data, int size);
extern void DwcData_ResetPlayerSlot(int playerId);
extern int DwcData_SendReliable(int a, void *b, int c);
extern int DwcData_SendUnreliable(int playerId, void *data, int size);
extern unsigned int DwcData_SendUnreliableToMask(unsigned int mask, void *data, int size);
extern int DwcData_SetPingCallback(int callback);
extern int DwcData_SetPlayerTimeout(int playerId, int timeout);
extern int DwcData_SetReceiveBuffer(int playerId, unsigned char *buffer, int size);
extern int DwcData_SetReceiveCallback(int callback);
extern int DwcData_SetSendCallback(int callback);
extern int DwcData_SetTimeoutCallback(int callback);
extern void DwcData_UpdateTransfers(void);

#endif /* GAME_DWC_DATA_H_ */
