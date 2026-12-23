#ifndef OV004_AOSS_H
#define OV004_AOSS_H

/* Buffalo's AOSS client (one-button wireless set-up), the Thumb code of overlay
 * 004: joins the access point's "ESSID-AOSS" network, talks to it over UDP port
 * 0x5790 and collects the wireless settings it hands out. */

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
typedef struct {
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
typedef struct {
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

typedef struct {
    int seconds;
    int microseconds;
} AossTimeval;

typedef struct {
    u8 length;
    u8 family;
    u16 port;
    u32 address;
} AossSockaddr;

typedef struct {
    int socket;
    s16 events;
    s16 result;
} AossPoll;

/* The two ends of the connection. */
typedef struct {
    u32 address;
    u8 unk4[12];
    u32 ownAddress;
} AossPeer;

/* The id of a request; its answer has the next number. */
typedef struct {
    u8 mac[6];
    u16 number;
} AossId;

typedef struct {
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
typedef struct {
    int socket;
    int length;
    int unk8;
    u8 data[1516];     /* an AossMessage */
} AossPacket;

extern void *(*data_ov004_02292170)(int size);      /* the caller's functions */
extern void (*data_ov004_02292174)(int step);
extern void (*data_ov004_0229217c)(void *p);
extern int data_ov004_022913a4;                     /* the messages are encrypted */
extern AossScanList *data_ov004_022913a8;
extern AossScanList *data_ov004_022913b0;           /* the network joined */
extern int data_ov004_022913b4;                     /* the last error */
extern AossPacket *data_ov004_022913b8;
extern AossId data_ov004_022913bc;                  /* the access point's */
extern AossSession data_ov004_022913d0;
extern u8 data_ov004_02291450[][0x80];              /* texts: an AossStation, then a name for each sort */
extern AossNetworks data_ov004_02291ad0[];
extern int data_ov004_0220a034;                     /* the socket, -1 for none */
extern AossAttempts data_ov004_0220a038;            /* {-1, -1} */
extern const char data_ov004_0220a098[];            /* "MELCO" */
extern const char data_ov004_0220a0a0[];            /* "ESSID-AOSS" */

extern u16 func_ov004_021dba78(void);                                   /* rand */
extern int func_ov004_021dbaf4(const char *s);                          /* strlen */
extern u16 func_ov004_021dbb08(u16 x);                                  /* ntohs */
extern u32 func_ov004_021dbb20(u32 x);                                  /* ntohl */
extern u16 func_ov004_021dbb58(u16 x);                                  /* htons */
extern u32 func_ov004_021dbb70(u32 x);                                  /* htonl */
extern void func_ov004_021dbc48(void *p, int value, int n);             /* memset */
extern void func_ov004_021dbc54(void *dst, const void *src, int n);     /* memcpy */
extern int func_ov004_021dbc64(const void *a, const void *b, int n);    /* memcmp */
extern void *func_ov004_021de03c(int size);                             /* malloc */
extern void func_ov004_021de028(void *p);                               /* free */
extern int func_ov004_021de050(int step);
extern void func_ov004_021de06c(u32 milliseconds);                      /* sleep */

/* The sockets. */
extern void func_ov004_021dba64(int socket, AossPoll *poll);
extern void func_ov004_021dba6c(AossPoll *poll);
extern void func_ov004_021dbba8(int socket);
extern int func_ov004_021dbbb0(int socket, AossSockaddr *address, int length);
extern int func_ov004_021dbbbc(int family, int type, int protocol);
extern int func_ov004_021dbbc4(int socket, int level, int option, const void *value, int length);
extern int func_ov004_021dbbc8(int socket, const void *buf, int length, int flags, AossSockaddr *to, int toLength);
extern int func_ov004_021dbbe0(int count, AossPoll *read, AossPoll *write, AossPoll *except, AossTimeval *timeout);
extern int func_ov004_021dbc2c(int socket, void *buf, int size, int flags, AossSockaddr *from, int *fromLength);
extern int func_ov004_021dbc8c(void);
extern int func_ov004_021dbcb8(u32 address, u32 netmask, u32 gateway);

/* The ciphers. Ids are scrambled with a two-round Feistel network, contents
 * with RC4. */
typedef struct {
    u32 i, j;
    u8 *state;
    u32 size;
} AossCipher;

extern void func_ov004_021dbd58(u8 *data, int size, u8 *buffer);
extern void func_ov004_021dbd94(const s8 *pad, u8 *data, int size);
extern void func_ov004_021dbdc0(int round, s8 *pad, int size, const s8 *key, int keyLength);
extern int func_ov004_021dbf40(AossCipher *cipher);
extern void func_ov004_021dbf88(AossCipher *cipher, u8 *out, const u8 *data, u32 size);
extern void func_ov004_021dbfb8(AossCipher *cipher, const u8 *key, u32 keyLength, u32 size);
extern int func_ov004_021dbe0c(void *data, int size, const char *key, int keyLength);
extern void func_ov004_021dbe98(int unused, u32 *table);
extern u32 func_ov004_021dbed4(u32 crc, const u8 *data, int size, int ready, u32 *table);
extern int func_ov004_021dbf14(const u8 *data, int size);
extern int func_ov004_021dc024(const u8 *data, u8 *out, int size, int checksum, const u8 *seed, const void *key, int keyLength);
extern int func_ov004_021dc0b8(const u8 *data, u8 *out, int size, s8 *checksum, void *seed, const void *key, int keyLength);

/* The messages. */
extern void func_ov004_021dc13c(void *message, int size, int target, int socket);
extern void func_ov004_021dc1a4(AossMessage *message, int command, int size, int flags, s8 checksum, s8 type, const void *id);
extern void func_ov004_021dc204(int encrypt, void *out, const void *data, s16 *size, s16 *flags, s8 *checksum);
extern s16 func_ov004_021dc260(u8 *out);
extern int func_ov004_021dc2ec(AossPeer *peer, AossId *ids, int socket);
extern int func_ov004_021dc35c(AossPeer *peer, AossId *ids, int socket);
extern int func_ov004_021dc450(AossPeer *peer, AossId *ids, int socket);
extern int func_ov004_021dc5a8(int state, AossPeer *peer, AossId *ids, int socket);
extern int func_ov004_021dc60c(int flags);
extern int func_ov004_021dc61c(int sort, u8 *data, int size, AossNetworks *networks, u8 (*names)[0x80]);
extern int func_ov004_021dc740(AossBlock *block, u8 *out);
extern int func_ov004_021dc784(AossBlock *block, AossWpaNetwork *out);
extern int func_ov004_021dc854(AossBlock *block, AossWepNetwork *out);
extern u32 func_ov004_021dc9b8(const u8 *p, int size);
extern int func_ov004_021dc9dc(u8 *data, AossStation *out);
extern int func_ov004_021dcab4(AossId *sent, AossId *received);
extern int func_ov004_021dcb08(int command, AossId *id);
extern int func_ov004_021dcb50(AossMessage *message);
extern int func_ov004_021dcc60(int state, AossPacket *packet, int *failures, AossId *ids);
extern int func_ov004_021dcd24(int state, AossPacket *packet, int *failures, AossId *ids);
extern int func_ov004_021dce2c(int state, AossPacket *packet, int *failures, AossId *ids);
extern int func_ov004_021dcf3c(int state, AossPacket *packet, int *failures, AossId *ids, int socket);

/* The session. */
extern int func_ov004_021dcff8(int step);
extern void func_ov004_021dd030(int count, AossId *ids, u8 *mac);
extern int func_ov004_021dd068(AossJoin *join);
extern int func_ov004_021dd0b4(AossScanList *list);
extern int func_ov004_021dd13c(const char *s, int length);
extern int func_ov004_021dd160(AossParams *params);
extern int func_ov004_021dd370(void);
extern void func_ov004_021dd37c(int error);
extern void func_ov004_021dd388(AossParams *params);
extern void func_ov004_021dd3dc(void);
extern u32 func_ov004_021dd414(u32 address, u32 netmask);
extern int func_ov004_021dd434(AossParams *params);

/* The wireless driver. */
typedef struct {
    u16 mask;
    u8 rate;            /* in 500 kbit/s */
} AossRate;

typedef struct {
    u8 size;            /* 1: 5 bytes, 2: 13, 3: 16 */
    u8 index;
} AossWepHeader;

extern OSMessageQueue data_ov004_02292190;
extern u32 data_ov004_02292180[4];                  /* its messages */
extern void *data_ov004_02292178;                   /* the memory of it all */
extern void func_ov004_021de5d0(void *message);      /* alarm: posts the message */

extern void func_ov004_021de5f8(AossScanList *out, WMBssDesc *desc, int joined);
extern void func_ov004_021de608(AossJoin *join, WMBssDesc *desc);
extern void func_ov004_021de63c(WMBssDesc *desc, AossScanEntry *entry);
extern int func_ov004_021de7d4(WMBssDesc *desc, void *wepKey, u32 mode);
extern int func_ov004_021de8ec(void);
extern int func_ov004_021de92c(void);
extern int func_ov004_021de970(const u8 *bssid, const u8 *name, int nameLength, u32 channels);
extern int func_ov004_021dea84(WMBssDesc *desc, int count);
extern int func_ov004_021de3e8(void);
extern int func_ov004_021de424(void);
extern int func_ov004_021de4e0(void *(*alloc)(int size), void (*release)(void *p));
extern int func_ov004_021de074(AossJoin *join, AossScanList *out);
extern int func_ov004_021de258(AossScanList **out);

/* How far the driver has come: 1 initialised, 3 idle, 5 scanning, 7 joined; 2, 4,
 * 6 and 8 while an answer is awaited. */
extern int data_ov004_022922f8;
extern u8 *data_ov004_022922e0;                     /* the wireless manager's work */
extern u32 data_ov004_022922e4;                     /* what to scan for */
extern WCMConfig *data_ov004_022922e8;
extern u32 data_ov004_022922ec;                     /* how to join */
extern const u8 *data_ov004_022922f0;               /* the bssid to scan for */
extern const u8 *data_ov004_022922f4;               /* the name to scan for */
extern void (*data_ov004_022922fc)(int message, int value);
extern WMBssDesc *data_ov004_02292300;            /* the network to join */
extern void *data_ov004_02292304;                   /* its key, the start of the memory */
extern u8 data_ov004_02292308[6];
extern u8 data_ov004_02292310[0x20];
extern const AossRate data_ov004_0220a0ac[12];

extern void func_ov004_021de5e4(int message, int value);        /* the driver's: posts the message */
extern int func_ov004_021de6dc(void (*handler)(int message, int value), void *memory, int size);
extern int func_ov004_021de884(void);
extern int func_ov004_021dead0(void);                           /* finishes the step awaited */
extern void func_ov004_021deb54(s16 *answer);

#endif
