#ifndef OV004_AOSS_H
#define OV004_AOSS_H

/* Buffalo's AOSS client (one-button wireless set-up), the Thumb code of overlay
 * 004: joins the access point's "ESSID-AOSS" network, talks to it over UDP and
 * collects the wireless settings it hands out. */

#include "game/ov004_wifi_scene.h"
#include "ov004_sdk.h"

/* One item of a message. `next` is the offset of the following item, 0 for the
 * last one. All numbers are big-endian. */
typedef struct {
    u8 type;
    u8 kind;
    u16 length;
    u16 next;
    u8 value[1];
} AossItem;

/* A block of a message: `length` bytes of items or of plain data. */
typedef struct AossBlock {
    u8 type;
    u8 pad;
    u16 length;
    u8 data[1];
} AossBlock;

typedef struct {
    u8 type;
    u8 pad;
    u16 length;
    u32 value;
} AossValueBlock;

#include "ov004_aoss_params.h"

#define AOSS_PORT 0x5790
#define AOSS_OWN_ADDRESS 0xc0a80b65     /* 192.168.11.101: ours in the "ESSID-AOSS" network */
#define AOSS_PEER_ADDRESS 0xc0a80b01    /* 192.168.11.1: the access point's */

/* What Ov004_CheckAossScan returns. */
enum { AOSS_SCAN_ONE, AOSS_SCAN_SEVERAL = 4, AOSS_SCAN_NONE };

/* gOv004_AossError: those that decide the result. */
enum {
    AOSS_ERROR_NO_ANSWER_1 = 15,
    AOSS_ERROR_NO_ANSWER_2,
    AOSS_ERROR_NO_ANSWER_3,
    AOSS_ERROR_REFUSED_2 = 20,  /* the access point sent the error -2 */
    AOSS_ERROR_REFUSED_3,       /* -3 */
    AOSS_ERROR_REFUSED = 24     /* any other */
};

/* How often to try something, and the pause in milliseconds. */
typedef struct {
    s16 count;
    s16 interval;
} AossAttempts;

/* The state of the running session. */
typedef struct {
    u8 *name;
    int nameLength;
    u32 wanted;
    u32 received;
    u32 address;
    u32 netmask;
    s8 joined;
    s8 kind;
} AossSession;

/* A WEP network: its name and four keys. */
typedef struct {
    int unk0;
    u32 keyLength;
    char name[0x28];
    u8 keys[4][0x40];
} AossWepNetwork;

/* A WPA network: its name and pass phrase. */
typedef struct {
    int unk0;
    u32 keyLength;
    char name[0x28];
    char key[0x40];
} AossWpaNetwork;

typedef struct {
    u8 unk0[8];
    AossWepNetwork wep64;
    AossWepNetwork wep128;
    AossWpaNetwork wpaTkip;
    AossWpaNetwork wpaAes;
    u8 unk348[8];
} AossNetworks;

/* The access point's description of itself. */
typedef struct {
    u8 text0[0x80];
    u8 text1[0x80];
    u8 number[4];
} AossStation;

/* The network to join. */
typedef struct AossJoin {
    int nameLength;
    u8 name[0x20];
    int security;
    u32 keyLength;
    u8 key[16];
} AossJoin;

/* One network found by a scan. */
typedef struct {
    int length;
    char name[0x20];
    int channel;
    u8 unk28[8];
    u8 bssid[6];
    int rateCount;
    u8 rates[16];       /* in 500 kbit/s, 0x80: a basic rate */
    int beaconPeriod;
    int flags;          /* 1: an access point, 2: ad hoc */
} AossScanEntry;

typedef struct {
    int count;
    AossScanEntry entries[1];
} AossScanList;

typedef struct AossTimeval {
    int seconds;
    int microseconds;
} AossTimeval;

/* The two ends of the connection. */
typedef struct AossPeer {
    u32 address;
    u8 unk4[12];
    u32 ownAddress;
} AossPeer;

/* The id of a request; its answer has the next number. */
typedef struct AossId {
    u8 mac[6];
    u16 number;
} AossId;

typedef struct AossMessage {
    u16 version;
    u16 unk2;
    u16 unk4;
    u16 command;
    u16 unk8;
    u16 size;           /* of the contents */
    u16 flags;
    u8 checksum;
    u8 type;
    AossId id;          /* scrambled */
    u8 data[];
} AossMessage;

/* A received packet. */
typedef struct AossPacket {
    int socket;
    int length;
    int unk8;
    u8 data[1516];     /* an AossMessage */
} AossPacket;

extern void *(*gOv004_AossMallocFunc)(int size);      /* the caller's functions */
extern void (*gOv004_AossStepFunc)(int step);
extern void (*gOv004_AossFreeFunc)(void *p);
typedef struct {
    u32 value, multiplier, increment;
} AossGenerator;

extern int gOv004_AossRandomSeeded;
extern AossGenerator gOv004_AossRandomContext;
extern int gOv004_AossEncrypted;                     /* the messages are encrypted */
extern AossScanList *gOv004_AossScans;
extern AossScanList *gOv004_AossJoined;           /* the network joined */
extern int gOv004_AossError;                     /* the last error */
extern AossPacket *gOv004_AossPacket;
extern AossId gOv004_AossPeerId;                  /* the access point's */
extern AossSession gOv004_AossSession;

extern u8 gOv004_AossCipherKey[2];
extern u8 gOv004_AossCipherSharedKey[98];
extern u8 gOv004_AossTexts[5][0x80]; /* texts: an AossStation, then a name for each sort */
/* Ov004_HandleAossAnswer2 clears both, Ov004_StoreAossSettings reads the first. */
#define AOSS_NETWORK_SETS 2
extern AossNetworks gOv004_AossNetworks[AOSS_NETWORK_SETS];
extern int gOv004_AossSocket;                     /* the socket, -1 for none */
extern AossAttempts gOv004_AossScanAttempts;            /* {-1, -1} */
extern char gOv004_AossMaker[8];            /* "MELCO" */
extern char gOv004_AossNetworkName[12];     /* "ESSID-AOSS" */

extern u16 Ov004_AossRandom(void);                                   /* rand */
extern int Ov004_AossStrlen(const char *s);                          /* strlen */
extern u16 Ov004_AossNtohs(u16 x);                                  /* ntohs */
extern u32 Ov004_AossNtohl(u32 x);                                  /* ntohl */
extern u16 Ov004_AossHtons(u16 x);                                  /* htons */
extern u32 Ov004_AossHtonl(u32 x);                                  /* htonl */
extern void Ov004_AossMemset(void *p, int value, int n);             /* memset */
extern void Ov004_AossMemcpy(void *dst, const void *src, int n);     /* memcpy */
extern int Ov004_AossMemcmp(const void *a, const void *b, int n);    /* memcmp */
extern void *Ov004_AossMalloc(int size);                             /* malloc */
extern void Ov004_AossFree(void *p);                               /* free */
extern int Ov004_CallAossStepFunc(int step);
extern void Ov004_AossSleep(u32 milliseconds);                      /* sleep */

/* The sockets. */
extern void Ov004_SetAossReadPoll(int socket, PollFd *poll);
extern void Ov004_ClearAossPoll(PollFd *poll);
extern void Ov004_AossCloseSocket(int socket);
extern int Ov004_AossBind(int socket, SocketAddress *address, int length);
extern int Ov004_AossOpenSocket(int family, int type, int protocol);
extern int Ov004_IgnoreAossSocketOption(int socket, int level, int option, const void *value,
                                     int length);
extern int Ov004_AossSendTo(int socket, const void *buf, int length, int flags, SocketAddress *to,
                            int toLength);
extern int Ov004_PollAossReadSocket(int count, PollFd *read, PollFd *write, PollFd *except,
                            AossTimeval *timeout);
extern int Ov004_AossReceiveFrom(int socket, void *buf, int size, int flags, SocketAddress *from,
                                 int *fromLength);
extern int Ov004_StopAossSockets(void);
extern int Ov004_StartAossSockets(u32 address, u32 netmask, u32 gateway);

/* The ciphers. Ids are scrambled with a two-round Feistel network, contents
 * with RC4. */
typedef struct AossCipher {
    u32 i, j;
    u8 *state;
    u32 size;
} AossCipher;

extern void Ov004_SwapAossHalves(u8 *data, int size, u8 *buffer);
extern void Ov004_XorAossPad(const s8 *pad, u8 *data, int size);
extern void Ov004_MakeAossPad(int round, s8 *pad, int size, const s8 *key, int keyLength);
extern int Ov004_GetAossCipherByte(AossCipher *cipher);
extern void Ov004_RunAossCipher(AossCipher *cipher, u8 *out, const u8 *data, u32 size);
extern void Ov004_InitAossCipher(AossCipher *cipher, const u8 *key, u32 keyLength, u32 size);
extern int Ov004_ScrambleAossId(void *data, int size, const char *key, int keyLength);
extern void Ov004_FillAossCrcTable(int unused, u32 *table);
extern u32 Ov004_UpdateAossCrc(u32 crc, const u8 *data, int size, int ready, u32 *table);
extern int Ov004_GetAossChecksum(const u8 *data, int size);
extern int Ov004_DecryptAossData(const u8 *data, u8 *out, int size, int checksum, const u8 *seed,
                                 const void *key, int keyLength);
extern int Ov004_EncryptAossData(const u8 *data, u8 *out, int size, s8 *checksum, void *seed,
                                 const void *key, int keyLength);

/* The messages. */
extern void Ov004_SendAossMessage(void *message, int size, int target, int socket);
extern void Ov004_FillAossHeader(AossMessage *message, int command, int size, int flags,
                                 s8 checksum, s8 type, const void *id);
extern void Ov004_PackAossData(int encrypt, void *out, const void *data, s16 *size, s16 *flags,
                               s8 *checksum);
extern s16 Ov004_WriteAossUserItems(u8 *out);
extern int Ov004_SendAossRequest3(AossPeer *peer, AossId *ids, int socket);
extern int Ov004_SendAossRequest2(AossPeer *peer, AossId *ids, int socket);
extern int Ov004_SendAossRequest1(AossPeer *peer, AossId *ids, int socket);
extern int Ov004_SendAossRequest(int state, AossPeer *peer, AossId *ids, int socket);
extern int Ov004_CanAossSenderDecrypt(int flags);
extern int Ov004_ReadAossNetworks(int sort, u8 *data, int size, AossNetworks *networks,
                                  u8 (*names)[0x80]);
extern int Ov004_ReadAossText(AossBlock *block, u8 *out);
extern int Ov004_ReadAossWpaNetwork(AossBlock *block, AossWpaNetwork *out);
extern int Ov004_ReadAossWepNetwork(AossBlock *block, AossWepNetwork *out);
extern u32 Ov004_ReadAossNumber(const u8 *p, int size);
extern int Ov004_ReadAossStation(u8 *data, AossStation *out);
extern int Ov004_CheckAossAnswerId(AossId *sent, AossId *received);
extern int Ov004_CheckAossSender(int command, AossId *id);
extern int Ov004_OpenAossMessage(AossMessage *message);
extern int Ov004_HandleAossAnswer3(int state, AossPacket *packet, int *failures, AossId *ids);
extern int Ov004_HandleAossAnswer2(int state, AossPacket *packet, int *failures, AossId *ids);
extern int Ov004_HandleAossAnswer1(int state, AossPacket *packet, int *failures, AossId *ids);
extern int Ov004_HandleAossPacket(int state, AossPacket *packet, int *failures, AossId *ids,
                                  int socket);

/* The session. */
extern int Ov004_ReportAossStep(int step);
extern void Ov004_MakeAossIds(int count, AossId *ids, u8 *mac);
extern int Ov004_FillAossJoin(AossJoin *join);
extern int Ov004_CheckAossScan(AossScanList *list);
extern int Ov004_CheckAossText(const char *s, int length);
extern int Ov004_StoreAossSettings(AossParams *params);
extern int Ov004_GetAossError(void);
extern void Ov004_SetAossError(int error);
extern void Ov004_StartAossSession(AossParams *params);
extern void Ov004_FreeAossScans(void);
extern u32 Ov004_GetNextAossAddress(u32 address, u32 netmask);
extern int Ov004_RunAossSession(AossParams *params);

/* The wireless driver. */
typedef struct {
    u16 mask;
    u8 rate;            /* in 500 kbit/s */
} AossRate;

#include "game/ov004_aoss_key.h"

extern ClientQueue gOv004_AossMessageQueue;
extern void *gOv004_AossMessages[4];                  /* its messages */
extern void *gOv004_AossDriverMemory;                   /* the memory of it all */
extern void Ov004_PostAossAlarm(void *message);      /* alarm: posts the message */

extern void Ov004_FillAossJoinedList(AossScanList *out, ClientNetwork *desc, int joined);
extern void Ov004_SetAossNetworkName(AossJoin *join, ClientNetwork *desc);
extern void Ov004_FillAossScanEntry(ClientNetwork *desc, AossScanEntry *entry);
extern int Ov004_JoinAossWcm(ClientNetwork *desc, void *wepKey, u32 mode);
extern int Ov004_LeaveAossWcm(void);
extern int Ov004_EndAossWcmScan(void);
extern int Ov004_StartAossWcmScan(const u8 *bssid, const u8 *name, int nameLength, u32 channels);
extern int Ov004_CopyAossScan(ClientNetwork *desc, int count);
extern int Ov004_LeaveAossNetwork(void);
extern int Ov004_StartAossDriver(void *(*alloc)(int size), void (*release)(void *p));
extern int Ov004_JoinAossNetwork(AossJoin *join, AossScanList *out);
extern int Ov004_ScanForAoss(AossScanList **out);

extern int gOv004_AossDriverState;                  /* DRIVER_... */
extern u8 *gOv004_AossWcmWork;                     /* the wireless manager's work */
extern u32 gOv004_AossScanMode;                     /* what to scan for */
extern WcmConfig *gOv004_AossWcmConfig;
extern u32 gOv004_AossJoinMode;                     /* how to join */
extern const u8 *gOv004_AossScanBssid;               /* the bssid to scan for */
extern const u8 *gOv004_AossScanName;               /* the name to scan for */
extern void (*gOv004_AossWcmHandler)(int message, int value);
extern ClientNetwork *gOv004_AossJoinDesc;            /* the network to join */
extern void *gOv004_AossJoinKey;                   /* its key, the start of the memory */
extern u8 gOv004_AossScanBssidBuffer[6];
extern u8 gOv004_AossScanNameBuffer[0x20];
extern AossRate gOv004_AossRates[12];

extern void Ov004_PostAossMessage(int message,
                                int value);        /* the driver's: posts the message */
extern int Ov004_StartAossWcm(void (*handler)(int message, int value), void *memory, int size);
extern int Ov004_EndAossWcm(void);
extern int Ov004_StartAossWcmTransition(void);                           /* starts the next transition */
extern void Ov004_HandleAossWcmAnswer(void *event);

#endif
