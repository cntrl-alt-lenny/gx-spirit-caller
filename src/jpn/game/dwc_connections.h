#ifndef GAME_DWC_CONNECTIONS_H_
#define GAME_DWC_CONNECTIONS_H_

#include "../game/dwc_status.h"
#include "../game/datagrams.h"
#include "../game/dwc_session.h"

/* Manage player connections, socket events and link loss. */

extern int Dwc_CheckConnectionCompletion(void);
extern int Dwc_CheckPeerSocketResult(int code);
extern void Dwc_ClearConnections(void);
extern void Dwc_CloseConnection(void);
extern int Dwc_ClosePlayerConnection(int playerId);
extern int Dwc_EndMatch(void);
extern int Dwc_GetLinkLevel(void);
extern int Dwc_HandleLinkLoss(void);
extern void Dwc_HandleMatchResult(int error, int isCancelled, int isSelf, int isHost,
    int friendIndex, void *unused);
extern void Dwc_HandleSocketError(Gt2Socket *socket);
extern int Dwc_HasPlayerConnection(int key);
extern int Dwc_HostFriendMatch(int playerCount, DwcFriendMatchCallback callback, int arg,
    DwcNewPeerCallback newPlayerCallback, void *newPlayerArg);
extern void Dwc_InitConnection(DwcLink *link, int dmaNumber, int unused, int computePriority);
extern void Dwc_InitDefaultConnection(DwcLink *link);
extern int Dwc_IsLinkLost(void);
extern int Dwc_IsPlayerConnected(int playerId);
extern int Dwc_JoinFriend(int friendIndex, DwcFriendMatchCallback callback, int arg,
    DwcNewPeerCallback newPlayerCallback, void *newPlayerArg);
extern int Dwc_OpenPeerSocket(void);
extern int Dwc_RemovePlayer(int code);
extern int Dwc_SearchForOpponent(int playerCount, const char *filter, DwcMatchCallback callback,
    int arg, DwcEvaluateCallback rateCallback, void *rateArg);
extern int Dwc_SetClosedCallback(DwcClosedCallback callback, int arg);
extern void Dwc_StartConnection(void);
extern void Dwc_StepConnection(void);

#endif /* GAME_DWC_CONNECTIONS_H_ */
