#ifndef GAME_GS_DATA_H_
#define GAME_GS_DATA_H_

/* Send profile data requests and handle replies. */

extern void GsData_ClearRequests(void);
extern void GsData_CloseConnection(void);
extern void GsData_DispatchReply(char *self, int offset);
extern char *GsData_FindReplyField(char *s, char *name);
extern void GsData_HandleAuthReply(void *arg, int unused1);
extern void GsData_HandleGetDataReply(char *s, int unused1);
extern void GsData_HandleProfileIdReply(void *reply, int unused1);
extern void GsData_HandleSetDataReply(char *s, int unused1);
extern int GsData_HasSocket(void);
extern int GsData_IsSocketReadable(int p);
extern int GsData_ProcessReplies(char *cur, int remaining);
extern int GsData_ReceiveReplies(void);
extern void GsData_XorWithKey(signed char *buf, int len);

#endif /* GAME_GS_DATA_H_ */
