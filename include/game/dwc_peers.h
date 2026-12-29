#ifndef GAME_DWC_PEERS_H_
#define GAME_DWC_PEERS_H_

/* Start and cancel matches and track peers as they join or leave. */

extern int DwcMatch_CanCancelMatch(void);
extern int DwcMatch_CheckConnectResult(int code);
extern int DwcMatch_CheckGpResult(int result);
extern int DwcMatch_CopySlashField(char *out, char *path, int count);
extern int DwcMatch_GetAidList(unsigned char **playerIds);
extern int DwcMatch_GetMaskedPeerCount(void);
extern int DwcMatch_GetMatchType(void);
extern int DwcMatch_GetPeerCount(void);
extern int DwcMatch_GetPlayerList(unsigned char **playerIds);
extern void DwcMatch_HandleBuddyCommand(int unused, int profileId, char *command);
extern int DwcMatch_HandleMatchCommand(int command, int profileId, int address, int port,
    int *data, int count);
extern int DwcMatch_IsWorkMissing(int x);
extern void DwcMatch_RecountPeers(void);
extern int DwcMatch_RecoverPeerUnlessClosing(int profileId);
extern void DwcMatch_ReleaseWork(void);
extern int DwcMatch_RemovePeerAt(int index, int count);
extern int DwcMatch_RemovePeerByProfileId(int profileId, int count);
extern int DwcMatch_RequestCancellation(void);
extern int DwcMatch_SendBuddyCommand(void *gpConnection, int command, int profileId, char *message);
extern int DwcMatch_SetMatchOption(int option, void *value, int unused);
extern void DwcMatch_SetWork(void *p);
extern void DwcMatch_UpdateMatch(int runMatchLogic);

#endif /* GAME_DWC_PEERS_H_ */
