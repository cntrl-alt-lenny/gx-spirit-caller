#ifndef GAME_NAT_DATA_H_
#define GAME_NAT_DATA_H_

struct DArray;

extern struct DArray *gGsNatNegotiations;
extern char gGsNatHostNameFormat[8];    /* "%s.%s" */
/* replaces the host name of the second server if not null */
extern char *gGsNatSecondServerHostName;
extern char *gGsNatFirstServerHostOverride;    /* the same for the first server */
extern unsigned int gGsNatServer2Address;    /* the address of the second server, 0 if not known */
extern unsigned int gGsNatServer1Address;    /* the address of the first server, 0 if not known */
extern char gGsNatFirstServerHost[28];    /* "natneg1.gs.nintendowifi.net" */
extern char gGsNatSecondServerHost[28];    /* "natneg2.gs.nintendowifi.net" */
extern unsigned char gGsNatReceiveBuffer[512];

#endif /* GAME_NAT_DATA_H_ */
