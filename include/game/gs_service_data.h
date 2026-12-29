#ifndef GAME_GS_SERVICE_DATA_H_
#define GAME_GS_SERVICE_DATA_H_

struct HashTable;

extern char gGsGameName[64];    /* the name of the game for the service */
extern char gGsBrowserKeyFormat[4];    /* "\%s" */
extern char gGsQueryBasicInfoRequest[16];    /* "\basic\\info\" */
extern char gGsQueryStatusRequest[12];    /* "\status\" */
extern char gGsServerListZeroAssertText[4];
extern const char *gGsListServerHostOverride;
extern char gGsServerListHostFormat[28];
extern char gGsServerListAssertText[16];    /* "slist != NULL" */
extern char gGsServerListCallbackAssertText[20];    /* "callback != NULL" */
extern char *gGsServerListQueryErrorPrefix;    /* "Query Error: " */
extern char gGsServerListInputLengthAssertText[12];    /* "inlen >= 0" */
extern char gGsServerListBufferLengthAssert[24];
/* ff ff ff ff: the address that ends the list */
extern unsigned char gGsServerListEndAddress[8];
extern char gGsServerListValAssertText[12];
extern char gGsServerListStateAssertText[32];    /* "slist->state == sl_disconnected" */
extern struct HashTable *gGsServer_StringTable;
extern char gGsServerPtrAssertText[8];    /* "server" */
extern char gGsServerFileName[12];    /* "sb_server.c" */
extern signed char *gGsServerTokenPosition;
extern char gGsServerIntFormat[4];    /* "%d" */
extern int gGsLastSocketError;
extern unsigned int *gGsLocalHostAddressList[2];
extern unsigned int gGsLocalHostAddress;
extern char *gGsLocalHostAliases[1];
extern char gGsLocalHostName[12];
extern int gGsRandomSeed;
extern signed char gGsAvailabilityHostOverride[64];
extern char gGsAvailabilityHostFormat[36];

#endif /* GAME_GS_SERVICE_DATA_H_ */
