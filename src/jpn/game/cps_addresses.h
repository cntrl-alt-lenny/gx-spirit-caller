#ifndef GAME_CPS_ADDRESSES_H_
#define GAME_CPS_ADDRESSES_H_

/* Both types are 32 bits. Using unsigned int here shortens dispatch_arp by eight bytes. */
extern unsigned long gOwnIpAddress;
extern unsigned int gSubnetMask;
extern unsigned int gDhcpServerAddress;
extern unsigned int gGatewayIpAddress;
extern unsigned int gDhcpRequestedIpAddress;

#endif
