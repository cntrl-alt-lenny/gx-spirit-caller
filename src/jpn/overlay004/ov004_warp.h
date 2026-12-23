#ifndef OV004_WARP_H
#define OV004_WARP_H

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

/* 0x254 bytes: func_ov004_021e0de0 clears it whole. */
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

typedef struct {
    u8 length;
    u8 family;
    u16 port;
    u32 address;
} WarpSockaddr;

/* RFC 1321. */
typedef struct {
    u32 state[4];
    u32 count[2];       /* in bits, the low word first */
    u8 buffer[64];
} WarpMd5;

typedef struct WarpSocketConfig WarpSocketConfig;

/* The caller's side. */
extern void *(*data_ov004_02292334)(int size);
extern void (*data_ov004_0229233c)(void *p);
extern void (*data_ov004_022923ac)(WarpStatus *status);
extern WarpSettings data_ov004_02292528;
extern int data_ov004_02292368;                     /* the step */
extern int data_ov004_022923a8;                     /* the result */
extern u32 data_ov004_0220a0e8;                     /* the deadline in milliseconds, -1 for none */
extern int data_ov004_02292340;                     /* to be stopped */
extern int data_ov004_02292394;                     /* the thread has been started */
extern int data_ov004_022923a4;                     /* the driver has been started */
extern int data_ov004_0220a0e4;                     /* the size of the stack */
extern int data_ov004_0220a0ec;                     /* how many networks a scan returns */
extern u8 *data_ov004_02292360;                     /* the stack */
extern OSThread data_ov004_02292468;

/* The session. */
extern int data_ov004_0220a0e0;                     /* write the addresses out */
extern int data_ov004_02292380;                     /* the access point wants our address */
extern u8 *data_ov004_0220a0dc;                     /* the message under construction */
extern const char data_ov004_0220a0f0[];            /* "******", the name of the open network */
extern const WarpKinds data_ov004_0220a0f8;
extern const WarpTag data_ov004_0220a1a4;           /* "WARP" */
extern WarpMac data_ov004_022923b4;                 /* our address */
extern WarpMac data_ov004_022923bc;                 /* the access point's */
extern char data_ov004_02292444[0x24];              /* the name of its network */
extern WarpMessage data_ov004_02292864;
extern int data_ov004_02292364;                     /* its size */
extern WarpPacket data_ov004_02293064;              /* the packet sent or received */
extern int data_ov004_02292344;                     /* the size of the one sent */
extern int data_ov004_0229234c;                     /* where the exchange has come to */
extern WarpFirstKey data_ov004_022923dc;
extern u8 data_ov004_02292404[8];                   /* the later key: the access point's half, then ours */
extern u8 data_ov004_0229240c[16];                  /* the MD5 sum our half is taken from */
extern u8 data_ov004_02292330;                      /* 1 when the settings had a name */
extern WarpReceived data_ov004_02292610;            /* what the access point sent */

extern void func_ov004_021def00(void);
extern int func_ov004_021def1c(WarpSettings *out);
extern int func_ov004_021def34(WarpStatus *out);
extern int func_ov004_021def74(void);
extern int func_ov004_021df02c(int priority, int count, void (*report)(WarpStatus *status), void *(*alloc)(int size), void (*release)(void *p), int stackSize);
extern int func_ov004_021df160(char *out, const WarpMac *mac);
extern int func_ov004_021df19c(char *out, s8 value);
extern void func_ov004_021df1d8(void *p);
extern void *func_ov004_021df1ec(int count, int size);
extern u32 func_ov004_021df218(void);               /* the time in milliseconds */
extern void func_ov004_021e0da0(void *unused);
extern int func_ov004_021e0de0(void);
extern int func_ov004_021e11fc(void);
extern int func_ov004_021e1390(u8 *out, const char *text, int length);
extern int func_ov004_021e1460(WarpMessage *message);
extern int func_ov004_021e1c00(void);

/* MD5. */
extern const u8 data_ov004_0220a10c[64];            /* the padding: 0x80, then zeros */
extern void func_ov004_021df23c(u8 *digest, const void *data, u32 size);
extern void func_ov004_021df268(u8 *dst, int value, u32 n);
extern void func_ov004_021df280(u8 *dst, const u8 *src, u32 n);
extern void func_ov004_021df29c(u32 *out, const u8 *in, u32 size);
extern void func_ov004_021df2cc(u8 *out, const u32 *in, u32 size);
extern void func_ov004_021df2fc(u32 *state, const u8 *block);
extern void func_ov004_021dfb58(u8 *digest, WarpMd5 *md5);
extern void func_ov004_021dfbb4(WarpMd5 *md5, const u8 *data, u32 size);
extern void func_ov004_021dfc34(WarpMd5 *md5);

/* The AES key wrap of RFC 3394 (the cipher is in ov004_aes.h). */
extern void func_ov004_021e0954(const u8 *a, const u8 *b, u8 *out);
extern int func_ov004_021e09a0(u8 *out, const u8 *in, u32 size, const u8 *key, u32 keySize);
extern int func_ov004_021e0b94(u8 *out, const u8 *in, u32 size, const u8 *key, u32 keySize);

/* The messages. */
extern int func_ov004_021e162c(WarpFirstKey *key, WarpSockaddr *unused);
extern int func_ov004_021e1748(u8 *mac);
extern int func_ov004_021e1758(WarpPacket *packet);
extern int func_ov004_021e17fc(WarpPacket *packet, int type, u8 *out, const u8 *key);
extern int func_ov004_021e185c(WarpPacket *packet, int *wantsMac);
extern int func_ov004_021e193c(WarpMessage *message, int type, const void *data, int size);
extern u8 *func_ov004_021e1968(u8 *out, int type, const void *data, int size);
extern int func_ov004_021e19d0(WarpPacket *packet, int type, WarpMessage *message, int size, const u8 *key);
extern u8 *func_ov004_021e1a94(WarpMessage *message, int *type, int *length);
extern u8 *func_ov004_021e1acc(u8 **position, u8 *end, int *type, int *length);
extern u8 *func_ov004_021e1b20(WarpPacket *packet, int *type, int *length);
extern int func_ov004_021e1b90(int socket, WarpSockaddr *unused, const void *data, int size);
extern int func_ov004_021e1b9c(int socket, const void *data, int size);
extern int func_ov004_021e1be0(int socket, WarpSockaddr *to, u8 *ownAddress, const void *data, int size);
extern int func_ov004_021e1eec(WarpAccessPointList *found, WarpAccessPointList *before, int *index);

/* The network and its driver. A driver step answers with a message; the messages
 * wait in a ring of four. */
extern int data_ov004_02292348;                     /* the network to join */
extern int data_ov004_02292350;                     /* joined */
extern int data_ov004_02292354;                     /* the sockets are running */
extern void *data_ov004_02292384;                   /* the memory of it all */
extern u8 *data_ov004_02292370;                     /* the driver's part */
extern WMBssDesc *data_ov004_0229238c;            /* the networks found */
extern int data_ov004_022923a0;                     /* how many fit */
extern int data_ov004_02292398;                     /* where the next message goes */
extern int data_ov004_0229239c;                     /* where the next one is read */
extern int data_ov004_022923cc[4];
extern OSMutex data_ov004_022923ec;
extern WarpSocketConfig data_ov004_0220a14c;
extern void func_ov004_021e20c0(void);
extern int func_ov004_021e2128(void);
extern int func_ov004_021e227c(void);
extern int func_ov004_021e22dc(int count);
extern void func_ov004_021e23a4(void *message);
extern void func_ov004_021e23b0(int message, int value);
extern int func_ov004_021e23ec(void);
extern void func_ov004_021e242c(void);
extern void func_ov004_021e2460(int name, void *p, int size);
extern void *func_ov004_021e2490(int name, int size);

/* How far the driver has come: 1 initialised, 3 idle, 5 scanning, 7 joined; 2, 4,
 * 6 and 8 while an answer is awaited. */
extern int data_ov004_0229235c;
extern WCMConfig *data_ov004_02292338;
extern void *data_ov004_02292358;                   /* the key to join with, the start of the memory */
extern u8 *data_ov004_0229236c;                     /* the wireless manager's work */
extern const u8 *data_ov004_02292374;               /* the bssid to scan for */
extern const u8 *data_ov004_02292378;               /* the name to scan for */
extern WMBssDesc *data_ov004_0229237c;            /* the network to join */
extern u32 data_ov004_02292388;                     /* how to join */
extern u32 data_ov004_02292390;                     /* what to scan for */
extern void (*data_ov004_022923b0)(int message, int value);
extern u8 data_ov004_022923c4[6];
extern u8 data_ov004_02292424[0x20];
extern int func_ov004_021e24c8(void);
extern int func_ov004_021e24d4(void (*handler)(int message, int value), void *memory, int size);
extern int func_ov004_021e25cc(WMBssDesc *desc, void *wepKey, u32 mode);
extern int func_ov004_021e267c(void);
extern int func_ov004_021e26e4(void);
extern int func_ov004_021e2724(const u8 *bssid, const u8 *name, int nameLength, u32 channels);
extern int func_ov004_021e2830(WMBssDesc *desc, int count);
extern int func_ov004_021e287c(void);               /* finishes the step awaited */
extern void func_ov004_021e2900(s16 *answer);

/* The C library. */
extern void *func_020a7274(void *dst, const void *src, int n);          /* memcpy */
extern void *func_020a72e0(void *dst, int value, int n);                /* memset */
extern int func_020a734c(const void *a, const void *b, int n);          /* memcmp */
extern int func_020aace8(const char *s);                                /* strlen */
extern char *func_020aad04(char *dst, const char *src);                 /* strcpy */

/* The sockets. */
extern u32 func_0206e100(void);                                         /* our address */
extern void func_0206e5fc(u32 address, u8 *out);                        /* as four bytes */
extern int func_0206ec40(int socket);                                   /* closes */
extern int func_0206ed08(int socket, void *buf, int size, int flags, WarpSockaddr *from);       /* receives */
extern int func_0206ee2c(int socket, WarpSockaddr *address);            /* binds */
extern int func_0206ee58(int family, int type, int protocol);           /* opens */
extern int func_0206ec58(int socket, const void *data, int size, int flags, WarpSockaddr *to);
extern int func_0206e73c(void);                                         /* ends */
extern int func_0206e748(WarpSocketConfig *config);                     /* starts */

#endif
