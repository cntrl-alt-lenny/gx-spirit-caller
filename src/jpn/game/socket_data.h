#ifndef GAME_SOCKET_DATA_H_
#define GAME_SOCKET_DATA_H_

extern unsigned int gSoclUdpDropCounts[2];
extern int gSoclErrorBusy;    /* holds SOCL_ERROR_BUSY */
#define SOC_HOST_NAME_SIZE 0x101    /* with the zero at the end */
extern char gSocHostEntryName[SOC_HOST_NAME_SIZE];
extern unsigned int *gSocHostAddressList[2];
extern unsigned int gSocHostAddress;
extern char gSocInetNtoaBuffer[16];
extern char gSocIpAddressFormat[12];

#endif /* GAME_SOCKET_DATA_H_ */
