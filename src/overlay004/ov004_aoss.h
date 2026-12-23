#ifndef OV004_AOSS_H
#define OV004_AOSS_H

/* Buffalo's AOSS client (one-button wireless set-up), the Thumb code of overlay
 * 004: joins the access point's "ESSID-AOSS" network, talks to it over UDP port
 * 0x5790 and collects the wireless settings it hands out. */

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef unsigned long long u64;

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

/* The settings handed out, as the caller gets them: keys and names closed
 * with a 0. */
typedef struct {
    u8 wep64Keys[4][6];
    char wep64Name[33];
    u8 wep128Keys[4][14];
    char wep128Name[33];
    char tkipKey[64];
    char tkipName[33];
    char aesKey[64];
    char aesName[33];
} AossSettings;

/* What the caller asks for, and the result. */
typedef struct {
    u16 security;       /* wanted ciphers, then the ones received */
    u8 kind;
    u8 pad3;
    u16 nameLength;     /* with the closing 0 */
    u8 name[0x100];
    s16 scanCount;      /* -1 in these five: the default */
    s16 scanInterval;
    s16 retryCount;
    s16 retryInterval;
    s16 timeout;
    u8 mac[6];
    u8 result;
    AossSettings settings;
} AossParams;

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
    char name[0x4c];
    int flags;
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

extern void *(*data_ov004_022923d0)(int size);      /* the caller's functions */
extern void (*data_ov004_022923d4)(int step);
extern void (*data_ov004_022923dc)(void *p);
extern int data_ov004_02291604;                     /* the messages are encrypted */
extern AossScanList *data_ov004_02291608;
extern AossScanList *data_ov004_02291610;           /* the network joined */
extern int data_ov004_02291614;                     /* the last error */
extern AossPacket *data_ov004_02291618;
extern AossId data_ov004_0229161c;                  /* the access point's */
extern AossSession data_ov004_02291630;
extern u8 data_ov004_022916b0[][0x80];              /* texts: an AossStation, then a name for each sort */
extern AossNetworks data_ov004_02291d30[];
extern int data_ov004_0220a294;                     /* the socket, -1 for none */
extern AossAttempts data_ov004_0220a298;            /* {-1, -1} */
extern const char data_ov004_0220a2f8[];            /* "MELCO" */
extern const char data_ov004_0220a300[];            /* "ESSID-AOSS" */

extern u16 func_ov004_021dbc8c(void);                                   /* rand */
extern int func_ov004_021dbd08(const char *s);                          /* strlen */
extern u16 func_ov004_021dbd1c(u16 x);                                  /* ntohs */
extern u32 func_ov004_021dbd34(u32 x);                                  /* ntohl */
extern u16 func_ov004_021dbd6c(u16 x);                                  /* htons */
extern u32 func_ov004_021dbd84(u32 x);                                  /* htonl */
extern void func_ov004_021dbe5c(void *p, int value, int n);             /* memset */
extern void func_ov004_021dbe68(void *dst, const void *src, int n);     /* memcpy */
extern int func_ov004_021dbe78(const void *a, const void *b, int n);    /* memcmp */
extern void *func_ov004_021de250(int size);                             /* malloc */
extern void func_ov004_021de23c(void *p);                               /* free */
extern int func_ov004_021de264(int step);
extern void func_ov004_021de280(u32 milliseconds);                      /* sleep */

/* The sockets. */
extern void func_ov004_021dbc78(int socket, AossPoll *poll);
extern void func_ov004_021dbc80(AossPoll *poll);
extern void func_ov004_021dbdbc(int socket);
extern int func_ov004_021dbdc4(int socket, AossSockaddr *address, int length);
extern int func_ov004_021dbdd0(int family, int type, int protocol);
extern int func_ov004_021dbdd8(int socket, int level, int option, const void *value, int length);
extern int func_ov004_021dbddc(int socket, const void *buf, int length, int flags, AossSockaddr *to, int toLength);
extern int func_ov004_021dbdf4(int count, AossPoll *read, AossPoll *write, AossPoll *except, AossTimeval *timeout);
extern int func_ov004_021dbe40(int socket, void *buf, int size, int flags, AossSockaddr *from, int *fromLength);
extern int func_ov004_021dbea0(void);
extern int func_ov004_021dbecc(u32 address, u32 netmask, u32 gateway);

/* The ciphers. Ids are scrambled with a two-round Feistel network, contents
 * with RC4. */
typedef struct {
    u32 i, j;
    u8 *state;
    u32 size;
} AossCipher;

extern void func_ov004_021dbf6c(u8 *data, int size, u8 *buffer);
extern void func_ov004_021dbfa8(const s8 *pad, u8 *data, int size);
extern void func_ov004_021dbfd4(int round, s8 *pad, int size, const s8 *key, int keyLength);
extern int func_ov004_021dc154(AossCipher *cipher);
extern void func_ov004_021dc19c(AossCipher *cipher, u8 *out, const u8 *data, u32 size);
extern void func_ov004_021dc1cc(AossCipher *cipher, const u8 *key, u32 keyLength, u32 size);
extern int func_ov004_021dc020(void *data, int size, const char *key, int keyLength);
extern void func_ov004_021dc0ac(int unused, u32 *table);
extern u32 func_ov004_021dc0e8(u32 crc, const u8 *data, int size, int ready, u32 *table);
extern int func_ov004_021dc128(const u8 *data, int size);
extern int func_ov004_021dc238(const u8 *data, u8 *out, int size, int checksum, const u8 *seed, const void *key, int keyLength);
extern int func_ov004_021dc2cc(const u8 *data, u8 *out, int size, s8 *checksum, void *seed, const void *key, int keyLength);

/* The messages. */
extern void func_ov004_021dc350(void *message, int size, int target, int socket);
extern void func_ov004_021dc3b8(AossMessage *message, int command, int size, int flags, s8 checksum, s8 type, const void *id);
extern void func_ov004_021dc418(int encrypt, void *out, const void *data, s16 *size, s16 *flags, s8 *checksum);
extern s16 func_ov004_021dc474(u8 *out);
extern int func_ov004_021dc500(AossPeer *peer, AossId *ids, int socket);
extern int func_ov004_021dc570(AossPeer *peer, AossId *ids, int socket);
extern int func_ov004_021dc664(AossPeer *peer, AossId *ids, int socket);
extern int func_ov004_021dc7bc(int state, AossPeer *peer, AossId *ids, int socket);
extern int func_ov004_021dc820(int flags);
extern int func_ov004_021dc830(int sort, u8 *data, int size, AossNetworks *networks, u8 (*names)[0x80]);
extern int func_ov004_021dc954(AossBlock *block, u8 *out);
extern int func_ov004_021dc998(AossBlock *block, AossWpaNetwork *out);
extern int func_ov004_021dca68(AossBlock *block, AossWepNetwork *out);
extern u32 func_ov004_021dcbcc(const u8 *p, int size);
extern int func_ov004_021dcbf0(u8 *data, AossStation *out);
extern int func_ov004_021dccc8(AossId *sent, AossId *received);
extern int func_ov004_021dcd1c(int command, AossId *id);
extern int func_ov004_021dcd64(AossMessage *message);
extern int func_ov004_021dce74(int state, AossPacket *packet, int *failures, AossId *ids);
extern int func_ov004_021dcf38(int state, AossPacket *packet, int *failures, AossId *ids);
extern int func_ov004_021dd040(int state, AossPacket *packet, int *failures, AossId *ids);
extern int func_ov004_021dd150(int state, AossPacket *packet, int *failures, AossId *ids, int socket);

/* The session. */
extern int func_ov004_021dd20c(int step);
extern void func_ov004_021dd244(int count, AossId *ids, u8 *mac);
extern int func_ov004_021dd27c(AossJoin *join);
extern int func_ov004_021dd2c8(AossScanList *list);
extern int func_ov004_021dd350(const char *s, int length);
extern int func_ov004_021dd374(AossParams *params);
extern int func_ov004_021dd584(void);
extern void func_ov004_021dd590(int error);
extern void func_ov004_021dd59c(AossParams *params);
extern void func_ov004_021dd5f0(void);
extern u32 func_ov004_021dd628(u32 address, u32 netmask);
extern int func_ov004_021dd648(AossParams *params);

/* The wireless driver. */
typedef struct {
    u8 unk0[0xc0];
} AossBssDesc;

typedef struct {
    u8 size;            /* 1: 5 bytes, 2: 13, 3: 16 */
    u8 index;
} AossWepHeader;

typedef struct {
    u8 state[0x2c];
} AossAlarm;

typedef struct AossMessageQueue AossMessageQueue;
extern AossMessageQueue data_ov004_022923f0;
extern void data_ov004_021de7e5(void *message);      /* alarm: posts the message */
extern int func_020924c0(AossMessageQueue *queue, u32 *message, int flags);
extern void func_0209360c(AossAlarm *alarm);
extern void func_02093454(AossAlarm *alarm, u64 delay, void (*handler)(void *), void *arg);
extern void func_020933bc(AossAlarm *alarm);

extern void func_ov004_021de80d_unk(AossScanList *out, AossBssDesc *desc, int joined);
extern void func_ov004_021de81d_unk(AossJoin *join, AossBssDesc *desc);
extern void func_ov004_021de851_unk(AossBssDesc *desc, AossScanEntry *entry);
extern int func_ov004_021de9e9_unk(AossBssDesc *desc, void *wepKey, u32 mode);
extern int func_ov004_021deb01_unk(void);
extern int func_ov004_021deb41_unk(void);
extern int func_ov004_021deb85_unk(const u8 *bssid, const u8 *name, int nameLength, u32 channels);
extern int func_ov004_021dec99_unk(AossBssDesc *desc, int count);
extern int func_ov004_021de5fc(void);
extern int func_ov004_021de288(AossJoin *join, AossScanList *out);
extern int func_ov004_021de46c(AossScanList **out);

/* The SDK's OS_MilliSecondsToTicks. */
#define AOSS_TICKS(ms) ((u64)(33514 * (u64)(ms) / 64))

#endif
