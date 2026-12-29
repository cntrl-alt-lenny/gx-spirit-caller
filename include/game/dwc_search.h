#ifndef GAME_DWC_SEARCH_H_
#define GAME_DWC_SEARCH_H_

#include "game/datagrams.h"

/* Advertise matches, search the server list and handle NAT negotiation. */

extern int DwcMatch_CheckBrowserResult(int code);
extern int DwcMatch_CheckNatFailureCode(int code);
extern int DwcMatch_CheckNatResult(int code);
extern int DwcMatch_CheckReportingResult(int code);
extern int DwcMatch_CheckServerFields(void *self);
extern void DwcMatch_ClearSearchKeys(void);
extern int DwcMatch_CountReportEntries(int kind, void *user);
extern int DwcMatch_FilterServers(int sortServers);
extern int DwcMatch_FormatSearchFilter(char *buf, int pid, int players, int type);
extern int DwcMatch_HandleNatFailure(int isNoMatter);
extern void DwcMatch_HandleNatId(unsigned int cookie, void *user);
extern void DwcMatch_HandleServerCommands(unsigned char *data, int size, void *user);
extern void DwcMatch_ListReportKeys(int kind, GsReportKeyList *keys, void *user);
extern void DwcMatch_OnReportError(int error, char *message, void *user);
extern void DwcMatch_PromoteWeightedServer(void);
extern int DwcMatch_RegisterIntKey(unsigned int id, const char *name, const int *value);
extern int DwcMatch_RegisterTextKey(unsigned int id, const char *name, const char *value);
extern void DwcMatch_ResetReportedCounts(void);
extern int DwcMatch_RouteUdpDatagram(Gt2Socket *socket, int address, int port, void *data,
    int length);
extern void DwcMatch_SetPublicAddress(unsigned int address, unsigned short port, void *user);
extern int DwcMatch_StartReporting(void);
extern void DwcMatch_UpdateReporting(GsReport *report);
extern void DwcMatch_WriteReportValue(int key, GsReportBuffer *report, void *user);

#endif /* GAME_DWC_SEARCH_H_ */
