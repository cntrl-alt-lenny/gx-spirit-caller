#ifndef GAME_CPS_SEND_BUFFER_H_
#define GAME_CPS_SEND_BUFFER_H_

extern unsigned char gCpsMaintenanceSendBuffer[0x180];
/* The DHCP message follows the 14-byte frame, 20-byte IP and 8-byte UDP headers. */
#define DHCP_SEND_BUFFER (gCpsMaintenanceSendBuffer + 42)

#endif
