#ifndef GAME_GS_REQUEST_DATA_H_
#define GAME_GS_REQUEST_DATA_H_

extern signed char gGsDataClosedMessageXorKey[16];
extern int gGsDataSocket;
extern int gGsDataReceivedLength;
extern signed char *gGsDataReceiveBuffer;
extern int gGsDataReceiveCapacity;
extern char gGsDataAuthReplyKey[12];
extern char gGsDataProfileIdReplyKey[12];
extern char gGsDataGetReplyTag[12];
extern char gGsDataSetReplyKey[12];
extern int gGsDataReplyBufferIndex;
extern char gGsDataKeySeparator[4];
extern char gGsDataReplyFieldBuffers[2][0x100];
extern char gGsData_EmptyString[4];
extern char gGsDataPauthrKey[8];
extern char gGsDataLidKey[4];    /* "lid" */
extern char gGsDataErrorMessageKey[8];
extern char gGsDataPidKey[4];
extern char gGsDataModKey[4];
extern char gGsDataGetPdrKey[8];
extern char gGsDataLengthKey[8];
extern char gGsDataReplyDataKey[8];
extern char gGsDataGetPidrKey[8];    /* "getpidr" */
extern char gGsDataSetPdrKey[8];
extern int data_0219e43c;

#endif /* GAME_GS_REQUEST_DATA_H_ */
