#ifndef OV004_WARP_H
#define OV004_WARP_H

#include <runtime/string.h>

/* NEC's WARPSTAR client (one-button wireless set-up), the second Thumb client of
 * overlay 004: waits for an access point to open its "******" network, joins it,
 * talks to it over UDP port 0xe601 and collects the wireless settings. MD5 makes
 * the session key, AES key wrap protects the messages. */

#include "ov004_sdk.h"

/* The numbers on the network are big-endian. */
#define WARP_SWAP16(x) (u16)((((u16)(x) >> 8) & 0xff) | (((u16)(x) << 8) & 0xff00))

static inline u64 Swap64(u64 x) {
    return ((x & 0x00000000000000ffULL) << 56) | ((x & 0x000000000000ff00ULL) << 40)
        | ((x & 0x0000000000ff0000ULL) << 24) | ((x & 0x00000000ff000000ULL) << 8)
        | ((x & 0x000000ff00000000ULL) >> 8) | ((x & 0x0000ff0000000000ULL) >> 24)
        | ((x & 0x00ff000000000000ULL) >> 40) | ((x & 0xff00000000000000ULL) >> 56);
}

#include "ov004_warp_params.h"

typedef struct {
    u8 bytes[6];
} WarpMac;

/* An access point as remembered from scan to scan. */
typedef struct {
    u32 nameLength;
    u8 name[0x24];
    WarpMac bssid;
    u16 encrypted;
} WarpAccessPoint;

typedef struct {
    u32 count;
    WarpAccessPoint entries[1];
} WarpAccessPointList;

typedef struct {
    u8 bytes[4];
} WarpTag;

/* The kinds of security we take, as in WarpSettings. */
typedef struct {
    u8 count;
    u8 kinds[6];
} WarpKinds;

/* The key of the first messages: the two addresses, the higher one first, and
 * "WARP". */
typedef struct {
    WarpMac high;
    WarpMac low;
    WarpTag tag;
} WarpFirstKey;

/* One item of a message; the next one starts at a multiple of 8. */
typedef struct {
    u16 type;
    u16 length;
    u8 value[1];
} WarpItem;

typedef struct {
    u16 length;         /* of the items */
    u8 pad2[6];
    u8 items[1];
} WarpMessage;

/* A WEP key as received. */
typedef struct {
    int isBinary;       /* otherwise text */
    int length;
    char key[0x20];
} WarpReceivedKey;

typedef struct {
    char text[0x40];
    int unk40[2];
} WarpReceivedWpaKey;

/* The settings as received. */
typedef struct {
    char name[0x20];
    u8 unk20[0xc];
    int security;       /* 0 none, 1 WEP, 2 and 3 WPA */
    int keyIndex;
    u8 unk34[0x28];
    WarpReceivedKey keys[4];
    WarpReceivedWpaKey wpaKey;
} WarpReceivedSettings;

/* 0x254 bytes: Ov004_RunWarpSetup clears it whole. */
typedef struct {
    u8 unk0[0x100];
    WarpReceivedSettings settings;
    u8 unk244[0x10];
} WarpReceived;

/* A packet: the message, open or wrapped, then the sum of all bytes. */
typedef struct {
    u16 type;
    u16 length;
    u8 pad4[2];
    u8 message[1];
} WarpPacket;

typedef SocketAddress WarpSockaddr;

/* RFC 1321. */
typedef struct {
    u32 state[4];
    u32 count[2];       /* in bits, the low word first */
    u8 buffer[64];
} WarpMd5;

typedef struct DwcApSocketSettings WarpSocketConfig;

/* The caller's side. */
extern void *(*gOv004_WarpMallocFunc)(int size);
extern void (*gOv004_WarpFreeFunc)(void *p);
extern void (*gOv004_WarpReportFunc)(WarpStatus *status);
extern WarpSettings gOv004_WarpSettings;
extern int gOv004_WarpStep;                     /* the step */
extern int gOv004_WarpResult;                     /* the result */
extern u32 gOv004_WarpDeadline;                     /* the deadline in milliseconds, -1 for none */
extern int gOv004_WarpStopping;                     /* to be stopped */
extern int gOv004_WarpThreadStarted;                     /* the thread has been started */
extern int gOv004_WarpDriverStarted;                     /* the driver has been started */
extern int gOv004_WarpStackSize;                     /* the size of the stack */
extern int gOv004_WarpScanSize;                     /* how many networks a scan returns */
extern u8 *gOv004_WarpStack;                     /* the stack */
extern ClientThread gOv004_WarpThread;

/* The session. */
extern int gOv004_WarpFormatsAddresses;                     /* format addresses in local buffers */
extern int gOv004_WarpWantsMac;                     /* the access point wants our address */
extern u8 *gOv004_WarpMessageOut;                     /* the message under construction */
extern char gOv004_WarpNetworkName[];            /* "******", the name of the open network */
extern WarpKinds gOv004_WarpKinds;
extern char gOv004_WarpTag[8];                 /* Only the four letters are copied. */
extern WarpMac gOv004_WarpOwnMac;                 /* our address */
extern WarpMac gOv004_WarpPeerMac;                 /* the access point's */
extern char gOv004_WarpPeerName[0x24];              /* the name of its network */
extern WarpMessage gOv004_WarpMessage;
extern int gOv004_WarpMessageSize;                     /* its size */
extern WarpPacket gOv004_WarpPacket;              /* the packet sent or received */
extern int gOv004_WarpSentSize;                     /* the size of the one sent */
extern int gOv004_WarpExchangeStep;                     /* where the exchange has come to */
extern WarpFirstKey gOv004_WarpFirstKey;
extern u8 gOv004_WarpSessionKey[8]; /* the later key: the access point's half, then ours */
extern u8 gOv004_WarpDigest[16];                  /* the MD5 sum our half is taken from */
extern u8 gOv004_WarpHasName;                      /* 1 when the settings had a name */
extern WarpReceived gOv004_WarpReceived;            /* what the access point sent */

extern void Ov004_ReportWarpStatus(void);
extern int Ov004_GetWarpSettings(WarpSettings *out);
extern int Ov004_GetWarpStatus(WarpStatus *out);
extern int Ov004_StopWarpClient(void);
extern int Ov004_StartWarpClient(int priority, int count, void (*report)(WarpStatus *status),
                                 void *(*alloc)(int size), void (*release)(void *p), int stackSize);
extern int Ov004_FormatWarpMac(char *out, const WarpMac *mac);
extern int Ov004_FormatWarpByte(char *out, s8 value);
extern void Ov004_WarpFree(void *p);
extern void *Ov004_WarpCalloc(int count, int size);
extern u32 Ov004_GetWarpTime(void);               /* the time in milliseconds */
extern void Ov004_RunWarpThread(void *unused);
extern int Ov004_RunWarpSetup(void);
extern int Ov004_ConvertWarpSettings(void);
extern int Ov004_ParseWarpHex(u8 *out, const char *text, int length);
extern int Ov004_ReadWarpSettings(WarpMessage *message);
extern int Ov004_FindWarpAccessPoint(void);

/* MD5. */
extern u8 gOv004_Md5Padding[64];            /* the padding: 0x80, then zeros */
extern void Ov004_GetMd5(u8 *digest, const void *data, u32 size);
extern void Ov004_Md5Memset(u8 *dst, int value, u32 n);
extern void Ov004_Md5Memcpy(u8 *dst, const u8 *src, u32 n);
extern void Ov004_Md5Decode(u32 *out, const u8 *in, u32 size);
extern void Ov004_Md5Encode(u8 *out, const u32 *in, u32 size);
extern void Ov004_Md5Transform(u32 *state, const u8 *block);
extern void Ov004_Md5Final(u8 *digest, WarpMd5 *md5);
extern void Ov004_Md5Update(WarpMd5 *md5, const u8 *data, u32 size);
extern void Ov004_Md5Init(WarpMd5 *md5);

/* The AES key wrap of RFC 3394 (the cipher is in ov004_aes.h). */
extern void Ov004_XorKeyWrapBlocks(const u8 *a, const u8 *b, u8 *out);
extern int Ov004_UnwrapKey(u8 *out, const u8 *in, u32 size, const u8 *key, u32 keySize);
extern int Ov004_WrapKey(u8 *out, const u8 *in, u32 size, const u8 *key, u32 keySize);

/* The messages. */
extern int Ov004_MakeWarpFirstKey(WarpFirstKey *key, WarpSockaddr *unused);
extern int Ov004_GetWarpOwnMac(u8 *mac);
extern int Ov004_MakeWarpFirstAnswer(WarpPacket *packet);
extern int Ov004_ReadWarpPacket(WarpPacket *packet, int type, u8 *out, const u8 *key);
extern int Ov004_CheckWarpFirstMessage(WarpPacket *packet, int *wantsMac);
extern int Ov004_MakeWarpMessage(WarpMessage *message, int type, const void *data, int size);
extern u8 *Ov004_AddWarpItem(u8 *out, int type, const void *data, int size);
extern int Ov004_MakeWarpPacket(WarpPacket *packet, int type, WarpMessage *message, int size,
                                const u8 *key);
extern u8 *Ov004_GetFirstWarpItem(WarpMessage *message, int *type, int *length);
extern u8 *Ov004_GetNextWarpItem(u8 **position, u8 *end, int *type, int *length);
extern u8 *Ov004_OpenWarpPacket(WarpPacket *packet, int *type, int *length);
extern int Ov004_SendWarpPacket(int socket, WarpSockaddr *unused, const void *data, int size);
extern int Ov004_BroadcastWarpPacket(int socket, const void *data, int size);
extern int Ov004_SendWarpPacketTo(int socket, WarpSockaddr *to, u8 *ownAddress, const void *data,
                                  int size);
extern int Ov004_CompareWarpScans(WarpAccessPointList *found, WarpAccessPointList *before,
                                  int *index);

/* The network and its driver. A driver step answers with a message; the messages
 * wait in a ring of four. */
extern int gOv004_WarpNetworkIndex;                     /* the network to join */
extern int gOv004_WarpHasJoined;                     /* joined */
extern int gOv004_WarpSocketsRunning;                     /* the sockets are running */
extern void *gOv004_WarpDriverMemory;                   /* the memory of it all */
extern u8 *gOv004_WarpDriverPart;                     /* the driver's part */
extern ClientNetwork *gOv004_WarpScans;            /* the networks found */
extern int gOv004_WarpScanLimit;                     /* how many fit */
extern int gOv004_WarpMessageIn;                     /* where the next message goes */
extern int gOv004_WarpMessageNext;                     /* where the next one is read */
extern int gOv004_WarpMessages[4];
extern SocketLock gOv004_WarpSocketMutex;
extern WarpSocketConfig gOv004_WarpSocketConfig;
extern void Ov004_LeaveWarpNetwork(void);
extern int Ov004_JoinWarpNetwork(void);
extern int Ov004_EndWarpDriver(void);
extern int Ov004_StartWarpDriver(int count);
extern void Ov004_PostWarpAlarm(void *message);
extern void Ov004_PostWarpMessage(int message, int value);
extern int Ov004_TakeWarpMessage(void);
extern void Ov004_ClearWarpMessages(void);
extern void Ov004_WarpSocketFree(int name, void *p, int size);
extern void *Ov004_WarpSocketAlloc(int name, int size);

/* How far the driver has come: 1 initialised, 3 idle, 5 scanning, 7 joined; 2, 4,
 * 6 and 8 while an answer is awaited. */
extern int gOv004_WarpDriverState;
extern WcmConfig *gOv004_WarpWcmConfig;
extern void *gOv004_WarpJoinKey; /* the key to join with, the start of the memory */
extern u8 *gOv004_WarpWcmWork;                     /* the wireless manager's work */
extern const u8 *gOv004_WarpScanBssid;               /* the bssid to scan for */
extern const u8 *gOv004_WarpScanName;               /* the name to scan for */
extern ClientNetwork *gOv004_WarpJoinDesc;            /* the network to join */
extern u32 gOv004_WarpJoinMode;                     /* how to join */
extern u32 gOv004_WarpScanMode;                     /* what to scan for */
extern void (*gOv004_WarpWcmHandler)(int message, int value);
extern u8 gOv004_WarpScanBssidBuffer[6];
extern u8 gOv004_WarpScanNameBuffer[0x20];
extern int Ov004_GetWarpDriverState(void);
extern int Ov004_StartWarpWcm(void (*handler)(int message, int value), void *memory, int size);
extern int Ov004_JoinWarpWcm(ClientNetwork *desc, void *wepKey, u32 mode);
extern int Ov004_EndWarpWcm(void);
extern int Ov004_LeaveWarpWcm(void);
extern int Ov004_StartWarpWcmScan(const u8 *bssid, const u8 *name, int nameLength, u32 channels);
extern int Ov004_CopyWarpScan(ClientNetwork *desc, int count);
extern int Ov004_FinishWarpWcmStep(void);               /* finishes the step awaited */
extern void Ov004_HandleWarpWcmAnswer(void *event);

/* The C library. */
extern int Runtime_GetStringLength(const char *s);                                /* strlen */

/* The sockets. */
extern unsigned int SOCL_GetHostID(void);                                         /* our address */
extern void SOC_U32to4U8(u32 address, u8 *dst);                        /* as four bytes */
extern int SOC_CloseSocket(int socket);                                   /* closes */
struct SocketAddress;
extern int SOC_RecvFrom(int sock, void *buf, int size, int flags,
                        struct SocketAddress *from);       /* receives */
struct SocketAddress;
extern int SOC_BindSocket(int socket, struct SocketAddress *src);            /* binds */
extern int SOC_OpenSocket(int family, int sel, int protocol);           /* opens */
struct SocketAddress;
extern int SOC_SendTo(int sock, const void *buf, int len, int flags, struct SocketAddress *to);
extern int SOC_CleanUpSockets(void);                                         /* ends */
struct DwcApSocketSettings;
extern int SOC_Startup(struct DwcApSocketSettings *settings);                     /* starts */

#endif
