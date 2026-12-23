#ifndef OV004_WIFI_H
#define OV004_WIFI_H

/* Types and functions shared by the Wi-Fi settings screen, the ARM code of
 * overlay 004 from 0x021e2efc to 0x02200dbc. Fields named unk_ are not
 * understood yet. */

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;

typedef struct {
    u16 x;
    u16 y;
} Point;

/* A screen area in pixels. */
typedef struct {
    u16 left;
    u16 top;
    u16 right;
    u16 bottom;
} Rect;

/* One hardware sprite entry; attr01 holds attributes 0 and 1. */
typedef struct {
    u32 attr01;
    u16 charNo : 10;
    u16 priority : 2;
    u16 palette : 4;
} Sprite;

/* A task is called with itself and the argument it was added with. */
typedef void (*TaskFunc)(void *task, void *arg);

/* A panel that slides off the bottom of the screen; result is the answer given. */
typedef struct {
    u8 unk_00[0xc];
    void *task;
    u8 unk_10[6];
    s8 result;
    u8 unk_17;
    u8 unk_18;
    u8 unk_19;
} PanelWork;

/* The on-screen keyboard. */
typedef struct {
    u8 unk_000[0x11c];
    u8 pressed;
    u8 page;
    s8 touched;
    u8 unk_11f[2];
    s8 cursor;
    u8 unk_122;
    u8 canDelete;
    u8 canType;
} Keyboard;

/* The on-screen number pad. */
typedef struct {
    struct TextCanvas *canvas[4];
    Sprite *digits[10];
    Sprite *smallKeys[2];
    struct ObjBlock *wideKeys[2];
    struct ObjBlock *texts[4];
    u8 unk_58[8];
    u8 pressed;
    s8 touched;
    u8 unk_62;
    s8 cursor;
    u8 unk_64[2];
    u8 canDelete;
    u8 canType;
    u8 canConfirm;
    u8 deleteHeld;
} NumberPad;

/* The list of access points that were found. */
typedef struct {
    u8 name[0x20];
    u8 unk_20[8];
    u8 status;
    u8 flags;
} Network;

typedef struct {
    Network *networks;
    void *palette;
    void *map;
    void *background;
    u8 unk_10[0x28];
    void *busy;
    u8 unk_3c[0x15];
    u8 visibleCount;
    u8 selected;
    u8 count;
    u8 confirmed;
    u8 delay;
    u8 unk_56;
    u8 disabled;
    u8 unk_58;
    u8 errorPlayed;
} NetworkList;

/* The manual connection settings screen. */
typedef struct {
    void *timerTask;
    u8 timers[4];
    void *files[3];
    struct BgText *text;
    Sprite *sprites[7];
    Sprite *logo;
    void *snapTask;
    void *scrollTask;
    u8 selected;
    u8 dragDelay;
    u8 unk_42;
    u8 autoDns;
    u8 scrolled;
    u8 dragging;
    u8 atEnd;
} ScreenWork;

/* The scroll bar. */
typedef struct {
    u8 unk_00[0x1a];
    u8 position;
    u8 unk_1b;
    u8 unk_1c;
    u8 state;
    u8 unk_1e;
} ScrollBar;

/* One saved connection, as stored. */
typedef struct {
    u8 unk_00[0xe7];
    u8 status;
    u8 unk_e8[7];
    u8 active;
    u8 owner[14];
    u16 crc;
} SettingsPage;

/* The connection being edited. */
typedef struct {
    u8 unk_00[0x40];
    u8 ssid[0x20];
    u8 unk_60[0x20];
    u8 key[0x10];
    u8 unk_90[0x30];
    u8 ip[4];
    u8 gateway[4];
    u8 dns1[4];
    u8 dns2[4];
    u8 unk_d0[0x16];
    u8 wepMode : 2;
    u8 wepFormat : 6;
    u8 setupType;
    u8 unk_e8[8];
    u8 netmask[4];
    u8 slot;
    u8 autoIp;
    u8 autoDns;
} ConnectionSettings;

typedef struct {
    SettingsPage pages[4];
    ConnectionSettings current;
    u16 crcTable[0x100];
} WirelessSettings;

typedef struct {
    u8 unk_00[0x90];
    void *handle;
} SoundWork;

typedef struct {
    u8 unk_00[0x14];
    void *task;
    u8 unk_18;
} Work02293c3c;

/* A message box with up to two buttons. */
typedef struct {
    void *panel;
    void *label;
    void *buttons[2];
    void *unk_10;
    void *task;
    u16 timer;
    s8 brightness;
    s8 selected;
    u8 layout;
} Dialog;

/* Local wireless play. */
typedef struct {
    u8 unk_00[8];
    int unk_08;
    u16 groupId;
    u16 entryFlag;
    u16 maxEntry;
    u16 multiBootFlag;
    u16 keySharing;
    u16 continuousSend;
    u16 beaconPeriod;
    u8 unk_1a[0x18];
    u16 channel;
    u16 parentMaxSize;
    u16 childMaxSize;
    u8 unk_38[8];
    int state;
    int mode;
    int unk_48;
    int unk_4c;
    u16 unk_50;
    u16 unk_52;
    int unk_54;
    u8 unk_58[0x1248];
    int sendBufferSize;
    int recvBufferSize;
} WirelessContext;

/* Sending the game to another console, then sharing data with it. */
typedef struct {
    u16 command;
    u16 block;
    u8 data[0x40];
} Packet;

typedef struct {
    u8 sendBuffer[0x100];
    Packet received[2];
    u8 unk_188[0x7c];
    u32 timeout;
    int hasReceived[16];
    u8 unk_248[0x400];
    u16 unk_648;
    u16 channel;
    u8 unk_64c[0x444];
    u8 state;
    u8 prevState;
    u8 id;
    u8 connected;
    u8 unk_a94[0x1c];
    Packet *sendPacket;
    const char *programPath;
    u8 unk_ab8[0x10];
    int unk_ac8;
} ShareWork;

extern PanelWork *data_ov004_02293ac8;
extern Keyboard *data_ov004_02293b1c;
extern NumberPad *data_ov004_02293b20;
extern NetworkList *data_ov004_02293bb4;
extern ScreenWork *data_ov004_02293bd4;
extern ScrollBar *data_ov004_02293c28;
extern WirelessSettings *data_ov004_02293c30;
extern SoundWork *data_ov004_02293c34;
extern Work02293c3c *data_ov004_02293c3c;
extern Dialog *data_ov004_02293c44;
extern WirelessContext *data_ov004_02293c68;
extern ShareWork *data_ov004_02293c6c;

/* Main program. */
extern int func_0208bd88(int numer, int denom);
extern int func_0208bde0(int numer, int denom);
extern void func_0208f7e8(void *src, int offset, u32 size);
extern void func_0208fb28(void *src, int offset, u32 size);
extern void func_0208ffec(void *src, int offset, u32 size);
extern void func_02093bfc(void);
extern void func_020945f4(void *dst, u8 value, u32 size);
extern void func_02094688(const void *src, void *dst, u32 size);

/* Overlay 004. */
extern void func_ov004_021e3620(void);
extern int func_ov004_021e3650(void);
extern void func_ov004_021e3690(s8 value);
extern int func_ov004_021e36b0(void);
extern void func_ov004_021e36c4(void);
extern int func_ov004_021e37f0(void);
extern void func_ov004_021e3a0c(int id);
extern void func_ov004_021e3a88(int value);
extern void func_ov004_021e3b10(const char *path, void (*load)(void *src, int offset, u32 size));
extern char *func_ov004_021e3b58(const char *path);
extern void func_ov004_021e3bb8(void);
extern void func_ov004_021e3e68(int index);
extern int func_ov004_021e78d0(void);
extern void func_ov004_021e7908(int a, int b);
extern void func_ov004_021e7944(int a, int b);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021f78b0(void);
extern void func_ov004_021f7fa4(const u8 *src, u8 *dst);
extern ConnectionSettings *func_ov004_021f8b00(void);
extern int func_ov004_021f8b84(void);
extern int func_ov004_021f8be8(int sound);
extern int func_ov004_021fa81c(void);
extern int func_ov004_021fa838(void);
extern u16 func_ov004_021fae0c(void);
extern void func_ov004_021fae20(u16 value);
extern int func_ov004_021fc2ac(void);
extern void func_ov004_021fcc10(int value);
extern void func_ov004_021fcc30(int state);
extern void func_ov004_021fdd38(void *block, ...);
extern void *func_ov004_021fdd74(const char *path, u32 *size, int align);
extern void func_ov004_021fe96c(void *pool, void *item);
extern int func_ov004_021feaa8(int value);
extern void func_ov004_021fec44(int a, int b, int c, int d);
extern int func_ov004_021fed24(int which);
extern void func_ov004_021feff8(int which);
extern struct BgText *func_ov004_021ff18c(int engine, int font);
extern void func_ov004_021ff510(const Point *pos, const Point *size, Rect *out);
extern void func_ov004_021ff834(int engine, int planes);
extern void func_ov004_021ff890(int a, int b);
extern void func_ov004_021ff8e4(void *ptr);
extern void func_ov004_021ff92c(void **block);
extern void *func_ov004_021ff97c(u32 size, int align);
extern void *func_ov004_021ff9a0(u32 size, int align);
extern int func_ov004_021ffc50(const Rect *rect);
extern int func_ov004_021ffd4c(int keys);
extern int func_ov004_021ffd70(int keys);
extern void func_ov004_02200224(void *next, void *node);
extern int func_ov004_02200740(const u8 *str, int max);
extern void func_ov004_02200aac(int list, void *task);
extern void *func_ov004_02200b60(int list, TaskFunc func, void *arg, u8 priority);

#endif
