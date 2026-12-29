#ifndef GAME_WIFI_LINK_H_
#define GAME_WIFI_LINK_H_

#include "game/link_packets.h"
#include "game/wifi_session.h"
#include "game/wifi_session_actions.h"

/* Run a wireless session, handle friend and link events and queue packets. */

extern void *SendQueue_Alloc(LinkSendList *list, int size);
extern void SendQueue_Clear(LinkSendList *list);
extern void SendQueue_FinishPackedMessages(LinkSendList *list);
extern void SendQueue_Free(LinkSendList *list);
extern void SendQueue_NotifyMessageResult(LinkMessage *message, int result);
extern void SendQueue_RemoveMessage(LinkSendList *list, LinkMessage *message);
extern void *Wifi_Alloc(int size, int align);
extern void *Wifi_AllocQueueMemory(int a, int b);
extern int Wifi_AllocateFriendList(WifiSession *session, int count);
extern void *Wifi_AllocateSessionMemory(int a, int b, int c);
extern void Wifi_ClearLinkReady(int error, int errorCode, int errorType);
extern void Wifi_CloseConnection(void *p);
extern int Wifi_ClosePlayerConnection(int unused, int b);
extern int Wifi_EnsureUserData(void);
extern int Wifi_EvaluateCandidate(int serverIndex, void *arg);
extern void Wifi_ForwardFirstFriendCallback(int a, int b, void *session, int unused);
extern void Wifi_ForwardReceivedData(int playerId, void *data, int size);
extern void Wifi_ForwardSecondFriendCallback(int a, int b, int c, int d, void *session);
extern void Wifi_Free(void *p);
extern void Wifi_FreeFriendList(WifiSession *session);
extern void Wifi_FreeSessionMemory(int kind, void *block, int size);
extern LinkTask *Wifi_GetLinkTask(void);
extern void Wifi_HandleDisconnect(int error, int isLocal, int isHost, int playerId,
    int friendIndex);
extern void Wifi_HandleFriendConfirmed(int friendIndex, WifiSession *session);
extern void Wifi_HandleMatchResult(int error, int isCancelled, int isSelf, int isHost,
    int friendIndex, int arg);
extern void Wifi_HandlePingResult(int latency, int playerId);
extern void Wifi_HandlePlayerTimeout(int playerId);
extern int Wifi_InitLinkTask(LinkTask *task);
extern int Wifi_InitSavedSettingsWithCallbacks(void);
extern void Wifi_OnConnectionClosed(int error, int isLocal, int isHost, int playerId,
    int friendIndex, int arg);
extern void Wifi_OnDataSent(int size, int playerId);
extern void Wifi_OnFriendRemoved(int removedIndex, int sameAsIndex, int arg);
extern void Wifi_OnFriendStatus(int friendIndex, int status, char *location, int arg);
extern void Wifi_OnFriendSyncDone(int error, int isChanged, int arg);
extern void Wifi_OnNewPlayer(int friendIndex, void *arg);
extern void Wifi_OnSearchDone(int error, int isCancelled, int arg);
/* Discard unsent messages marked as discardable, newest first. */
extern void SendQueue_DropUnstartedDiscardableMessages(LinkSendList *list);
extern void Wifi_QueueReceivedPackets(int ctx, unsigned char *buf, unsigned int size);
extern void Wifi_SetSession(WifiSession *session);
extern void Wifi_SetUpReceiveBuffers(WifiSession *session);
extern void Wifi_RecordDuplicateFriend(int friendIndex, int duplicateIndex);
extern void Wifi_UpdateLinkTask(TaskNode *node);
extern void Wifi_UpdateFriendOnlineFlag(int idx, int status, char *location);

#endif /* GAME_WIFI_LINK_H_ */
