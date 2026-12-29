#ifndef GAME_CPS_SEND_BUFFER_H_
#define GAME_CPS_SEND_BUFFER_H_
/* region_sync: this region's own header (the DHCP part of the buffer has a symbol of its own here). */

/* It lies 42 bytes into gCpsMaintenanceSendBuffer: the DHCP message follows the 14-byte frame,
 * 20-byte IP and 8-byte UDP headers. */
extern unsigned char gDhcpSendBuffer[0x156];
#define DHCP_SEND_BUFFER gDhcpSendBuffer

#endif
