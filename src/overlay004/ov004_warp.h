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
extern void *(*data_ov004_02292594)(int size);
extern void (*data_ov004_0229259c)(void *p);
extern void (*data_ov004_0229260c)(WarpStatus *status);
extern WarpSettings data_ov004_02292788;
extern u8 data_ov004_022927b0[4][0x20];             /* its keys; the original names them on their own */
extern u32 data_ov004_02292830[0x10];               /* its WPA key, copied as words */
extern int data_ov004_022925c8;                     /* the step */
extern int data_ov004_02292608;                     /* the result */
extern u32 data_ov004_0220a348;                     /* the deadline in milliseconds, -1 for none */
extern int data_ov004_022925a0;                     /* to be stopped */
extern int data_ov004_022925f4;                     /* the thread has been started */
extern int data_ov004_02292604;                     /* the driver has been started */
extern int data_ov004_0220a344;                     /* the size of the stack */
extern int data_ov004_0220a34c;                     /* how many networks a scan returns */
extern u8 *data_ov004_022925c0;                     /* the stack */
extern OSThread data_ov004_022926c8;

/* The session. */
extern int data_ov004_0220a340;                     /* write the addresses out */
extern int data_ov004_022925e0;                     /* the access point wants our address */
extern u8 *data_ov004_0220a33c;                     /* the message under construction */
extern const char data_ov004_0220a350[];            /* "******", the name of the open network */
extern const WarpKinds data_ov004_0220a358;
extern const WarpTag data_ov004_0220a404;           /* "WARP" */
extern WarpMac data_ov004_02292614;                 /* our address */
extern WarpMac data_ov004_0229261c;                 /* the access point's */
extern char data_ov004_022926a4[0x24];              /* the name of its network */
extern WarpMessage data_ov004_02292ac4;
extern int data_ov004_022925c4;                     /* its size */
extern WarpPacket data_ov004_022932c4;              /* the packet sent or received */
extern int data_ov004_022925a4;                     /* the size of the one sent */
extern int data_ov004_022925ac;                     /* where the exchange has come to */
extern WarpFirstKey data_ov004_0229263c;
extern u8 data_ov004_02292664[8];                   /* the later key: the access point's half, then ours */
extern u8 data_ov004_0229266c[16];                  /* the MD5 sum our half is taken from */
extern u8 data_ov004_02292590;                      /* 1 when the settings had a name */
extern WarpReceived data_ov004_02292870;            /* what the access point sent */
extern WarpReceivedSettings data_ov004_02292970;    /* its settings; the original names them on their own */
extern char data_ov004_022929d4[][sizeof(WarpReceivedKey)];     /* the text of its keys */
extern WarpReceivedWpaKey data_ov004_02292a6c;      /* its WPA key */

extern void func_ov004_021df114(void);
extern int func_ov004_021df130(WarpSettings *out);
extern int func_ov004_021df148(WarpStatus *out);
extern int func_ov004_021df188(void);
extern int func_ov004_021df240(int priority, int count, void (*report)(WarpStatus *status), void *(*alloc)(int size), void (*release)(void *p), int stackSize);
extern int func_ov004_021df374(char *out, const WarpMac *mac);
extern int func_ov004_021df3b0(char *out, s8 value);
extern void func_ov004_021df3ec(void *p);
extern void *func_ov004_021df400(int count, int size);
extern u32 func_ov004_021df42c(void);               /* the time in milliseconds */
extern void func_ov004_021e0fb4(void *unused);
extern int func_ov004_021e0ff4(void);
extern int func_ov004_021e1410(void);
extern int func_ov004_021e15a4(u8 *out, const char *text, int length);
extern int func_ov004_021e1674(WarpMessage *message);
extern int func_ov004_021e1e14(void);

/* MD5. */
extern const u8 data_ov004_0220a36c[64];            /* the padding: 0x80, then zeros */
extern void func_ov004_021df450(u8 *digest, const void *data, u32 size);
extern void func_ov004_021df47c(u8 *dst, int value, u32 n);
extern void func_ov004_021df494(u8 *dst, const u8 *src, u32 n);
extern void func_ov004_021df4b0(u32 *out, const u8 *in, u32 size);
extern void func_ov004_021df4e0(u8 *out, const u32 *in, u32 size);
extern void func_ov004_021df510(u32 *state, const u8 *block);
extern void func_ov004_021dfd6c(u8 *digest, WarpMd5 *md5);
extern void func_ov004_021dfdc8(WarpMd5 *md5, const u8 *data, u32 size);
extern void func_ov004_021dfe48(WarpMd5 *md5);

/* The AES key wrap of RFC 3394 (the cipher is in ov004_aes.h). */
extern void func_ov004_021e0b68(const u8 *a, const u8 *b, u8 *out);
extern int func_ov004_021e0bb4(u8 *out, const u8 *in, u32 size, const u8 *key, u32 keySize);
extern int func_ov004_021e0da8(u8 *out, const u8 *in, u32 size, const u8 *key, u32 keySize);

/* The messages. */
extern int func_ov004_021e1840(WarpFirstKey *key, WarpSockaddr *unused);
extern int func_ov004_021e195c(u8 *mac);
extern int func_ov004_021e196c(WarpPacket *packet);
extern int func_ov004_021e1a10(WarpPacket *packet, int type, u8 *out, const u8 *key);
extern int func_ov004_021e1a70(WarpPacket *packet, int *wantsMac);
extern int func_ov004_021e1b50(WarpMessage *message, int type, const void *data, int size);
extern u8 *func_ov004_021e1b7c(u8 *out, int type, const void *data, int size);
extern int func_ov004_021e1be4(WarpPacket *packet, int type, WarpMessage *message, int size, const u8 *key);
extern u8 *func_ov004_021e1ca8(WarpMessage *message, int *type, int *length);
extern u8 *func_ov004_021e1ce0(u8 **position, u8 *end, int *type, int *length);
extern u8 *func_ov004_021e1d34(WarpPacket *packet, int *type, int *length);
extern int func_ov004_021e1da4(int socket, WarpSockaddr *unused, const void *data, int size);
extern int func_ov004_021e1db0(int socket, const void *data, int size);
extern int func_ov004_021e1df4(int socket, WarpSockaddr *to, u8 *ownAddress, const void *data, int size);
extern int func_ov004_021e2100(WarpAccessPointList *found, WarpAccessPointList *before, int *index);

/* The network and its driver. A driver step answers with a message; the messages
 * wait in a ring of four. */
extern int data_ov004_022925a8;                     /* the network to join */
extern int data_ov004_022925b0;                     /* joined */
extern int data_ov004_022925b4;                     /* the sockets are running */
extern void *data_ov004_022925e4;                   /* the memory of it all */
extern u8 *data_ov004_022925d0;                     /* the driver's part */
extern WMBssDesc *data_ov004_022925ec;            /* the networks found */
extern int data_ov004_02292600;                     /* how many fit */
extern int data_ov004_022925f8;                     /* where the next message goes */
extern int data_ov004_022925fc;                     /* where the next one is read */
extern int data_ov004_0229262c[4];
extern OSMutex data_ov004_0229264c;
extern WarpSocketConfig data_ov004_0220a3ac;
extern void func_ov004_021e22d4(void);
extern int func_ov004_021e233c(void);
extern int func_ov004_021e2490(void);
extern int func_ov004_021e24f0(int count);
extern void func_ov004_021e25b8(void *message);
extern void func_ov004_021e25c4(int message, int value);
extern int func_ov004_021e2600(void);
extern void func_ov004_021e2640(void);
extern void func_ov004_021e2674(int name, void *p, int size);
extern void *func_ov004_021e26a4(int name, int size);

/* How far the driver has come: 1 initialised, 3 idle, 5 scanning, 7 joined; 2, 4,
 * 6 and 8 while an answer is awaited. */
extern int data_ov004_022925bc;
extern WCMConfig *data_ov004_02292598;
extern void *data_ov004_022925b8;                   /* the key to join with, the start of the memory */
extern u8 *data_ov004_022925cc;                     /* the wireless manager's work */
extern const u8 *data_ov004_022925d4;               /* the bssid to scan for */
extern const u8 *data_ov004_022925d8;               /* the name to scan for */
extern WMBssDesc *data_ov004_022925dc;            /* the network to join */
extern u32 data_ov004_022925e8;                     /* how to join */
extern u32 data_ov004_022925f0;                     /* what to scan for */
extern void (*data_ov004_02292610)(int message, int value);
extern u8 data_ov004_02292624[6];
extern u8 data_ov004_02292684[0x20];
extern int func_ov004_021e26dc(void);
extern int func_ov004_021e26e8(void (*handler)(int message, int value), void *memory, int size);
extern int func_ov004_021e27e0(WMBssDesc *desc, void *wepKey, u32 mode);
extern int func_ov004_021e2890(void);
extern int func_ov004_021e28f8(void);
extern int func_ov004_021e2938(const u8 *bssid, const u8 *name, int nameLength, u32 channels);
extern int func_ov004_021e2a44(WMBssDesc *desc, int count);
extern int func_ov004_021e2a90(void);               /* finishes the step awaited */
extern void func_ov004_021e2b14(s16 *answer);

/* The C library. */
extern void *func_020a7368(void *dst, const void *src, int n);          /* memcpy */
extern void *func_020a73d4(void *dst, int value, int n);                /* memset */
extern int func_020a7440(const void *a, const void *b, int n);          /* memcmp */
extern int func_020aaddc(const char *s);                                /* strlen */
extern char *func_020aadf8(char *dst, const char *src);                 /* strcpy */

/* The sockets. */
extern u32 func_0206e174(void);                                         /* our address */
extern void func_0206e670(u32 address, u8 *out);                        /* as four bytes */
extern int func_0206ecb4(int socket);                                   /* closes */
extern int func_0206ed7c(int socket, void *buf, int size, int flags, WarpSockaddr *from);       /* receives */
extern int func_0206eea0(int socket, WarpSockaddr *address);            /* binds */
extern int func_0206eecc(int family, int type, int protocol);           /* opens */
extern int func_0206eccc(int socket, const void *data, int size, int flags, WarpSockaddr *to);
extern int func_0206e7b0(void);                                         /* ends */
extern int func_0206e7bc(WarpSocketConfig *config);                     /* starts */

#endif
