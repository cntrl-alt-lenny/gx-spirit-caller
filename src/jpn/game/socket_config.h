#ifndef GAME_SOCKET_CONFIG_H_
#define GAME_SOCKET_CONFIG_H_

/* What SOCL_Startup is given. SOC_Startup builds it in gSocStartupConfig, 0x38 bytes. */
typedef struct SoclConfig {
    int useDhcp;               /* 0x00 */
    unsigned int address;      /* 0x04: this and the next four count without DHCP */
    unsigned int subnetMask;   /* 0x08 */
    unsigned int gateway;      /* 0x0c */
    unsigned int nameServers[2]; /* 0x10 */
    void *(*alloc)(unsigned int size); /* 0x18 */
    void (*free)(void *block);   /* 0x1c */
    int commandPacketCount;      /* 0x20 */
    int receiveBufferSize;       /* 0x24: 0 for the default; packets of all sockets arrive there */
    void *receiveBuffer;         /* 0x28: NULL: it is allocated */
    int unk2c;                   /* 0x2c: 0 for 11; goes to CPS_SetThreadPriority */
    int unk30;                   /* 0x30: 0 for 0x240; less 0x28 it becomes gCpsMss */
    int streamRecvBufferSize; /* 0x34: 0 for the default */
} SoclConfig;

/* What CPS_Startup is given. */
typedef struct CpsSettings {
    int mode; /* 1 when the address is set by hand, 0 with DHCP */
    void *(*alloc)(unsigned int size);
    void (*free)(void *block);
    void (*notify)(void); /* 0x0c */
    int (*linkIsOn)(void);
    unsigned long long seed; /* 0x14: of the random numbers; 0 takes the tick count */
    void *receiveBuffer;
    unsigned int receiveBufferSize; /* 0x20 */
    unsigned int mss;
    int requestedIpAddress; /* 0x28: asked of the DHCP server */
    int pollSleepTime;
} CpsSettings;

extern SoclConfig *gSoclConfig;
extern CpsSettings gSOCLi_CpsSettings;
/* The startup socket supplies a send pipe to sockets without one.
 * Creation failure gives SOCL_ERROR_NO_MEMORY (-49). */
extern struct Socket *gSoclStartupSocket;
extern int gSoclPollSleepTime;
extern unsigned int gSoclSavedIpAddress;
extern unsigned int gSOCLi_DhcpState;

#endif
