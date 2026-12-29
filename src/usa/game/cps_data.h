#ifndef GAME_CPS_DATA_H_
#define GAME_CPS_DATA_H_

extern unsigned int gCpsMd5StepConstants[64];
extern unsigned char gCpsSendFailed;    /* set by send_packet when the driver refuses the frame */
extern int gCPS_StopMaintenance;
extern int gCpsNetworkState;
extern int gCpsStartMode;
extern unsigned char gCpsMaintenanceReceiveBuffer[0x180];
extern int gCpsComputePriority;
extern int gCPS_ThreadPriority;
extern unsigned short gCpsLastLocalPort;
extern unsigned char gCpsSslRandomSeed[];
extern int gCpsPollSleepTime;
/* the largest segment: told to the peer, and a limit for our own */
extern unsigned short gCpsMss;
extern unsigned char gCpsIpConflict;    /* another host answered for our address */
extern char gDhcpHostName[12];    /* "NintendoDS" */
extern unsigned char gCpsBroadcastMacAddress[8];
extern unsigned short gCpsIpPacketId;    /* the last IP packet identifier */
extern unsigned short gCpsPingSequence;    /* the next echo sequence number */
extern unsigned long gCpsSslSessionIdCounter;    /* counts the session IDs we have made */
/* where the receive thread builds the TCP header */
extern unsigned char gCpsTcpipThreadTcpHeader[];
extern unsigned char gCpsSslRandomSeed_LastByte[];

#endif /* GAME_CPS_DATA_H_ */
