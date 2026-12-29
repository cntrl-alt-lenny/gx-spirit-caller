#ifndef GAME_GS_REPORT_DATA_H_
#define GAME_GS_REPORT_DATA_H_

extern char gGsReportUnknownName[8];
extern char gGsReportIntFormat[4];
extern char gGsReportFinalQueryIdText[20];    /* "final\\\\queryid\\1.1" */
extern int gGsReportLocalIpCount;
extern char gGsReportMasterHostFormat[32];
extern signed char gGsReportHostName[64];
extern unsigned char gGsReportReceiveBuffer[256];
extern char gGsReportBroadcastAddressText[16];    /* "255.255.255.255" */
extern char gGsReportLocalIpKeyFormat[12];
extern char gGsReportLocalPortKey[12];
extern char gGsReportNatNegKey[8];
extern char gGsReportNatNegOnValue[4];
extern char gGsReportNatNegOffText[4];
extern char gGsReportStateChangedKey[16];
extern char gGsReportGameNameKey[12];
extern char gGsReportPublicIpKey[12];
extern char gGsReportPublicPortKey[12];
extern char gGsReportEndpointFormat[12];
/* "No challenge value was received from the master server." */
extern char gGsReportNoChallengeError[56];
extern char gGsServerUnstoredQueryIdKey[8];
extern char gGsServerUnstoredFinalKey[8];

#endif /* GAME_GS_REPORT_DATA_H_ */
