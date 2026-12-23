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

typedef struct {
    u32 low : 4;
    u32 flags : 28;
} WifiOptions;

/* What one screen tells the next one. */
typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
} ScreenArgs;

typedef struct {
    u8 unk_00000[0x1e280];
    char unk_1e280[0x18];
    int unk_1e298;
} Work02293b54;

typedef struct {
    u8 unk_00[0x60];
    void *pool;
} Work02293b50;

/* The screen where a name is typed. */
typedef struct {
    struct BgText *background;
    Sprite *cursor;
    u8 name[33];
    u8 length;
} NameEntry;

/* A palette copy that a task carries out. */
typedef struct {
    const void *src;
    void *dst;
} PaletteCopy;

/* What the wireless library passes to its callbacks; scans get a longer one. */
typedef struct Callback {
    u16 apiid;
    u16 errcode;
} Callback;

typedef struct ScanCallback ScanCallback;

/* The settings of a wireless scan. */
typedef struct {
    u8 id[8];
    u8 unk_08;
    u8 searching;
    u8 unk_0a[2];
    u16 nickname[10];
} NetworkName;

typedef struct {
    void *scanBuf;
    u16 scanBufSize;
    u16 channelList;
    u16 maxChannelTime;
    u8 bssid[6];
    u16 scanType;
    u16 nameLength;
    NetworkName name;
    u16 nameMatchLength;
    u16 unk_36[7];
} ScanParam;

/* Searching for access points. */
typedef struct {
    u8 name[0x20];
    u8 bssid[6];
    u16 linkLevel;
    u8 security;
} AccessPoint;

typedef struct {
    u8 wirelessWork[0xf00];
    u8 scanBuf[0x400];
    AccessPoint found[20];
    ScanParam scan;
} AccessPointSearch;

/* Searching for another console. */
typedef struct {
    u16 state;
    u16 unk_02[0x3df];
} WirelessStatus;

typedef struct {
    u8 bssid[6];
    u8 searching;
} FoundParent;

typedef struct {
    u8 wirelessWork[0xf00];
    u8 scanBuf[0x400];
    FoundParent found[16];
    void (*callback)(int result);
    ScanParam scan;
    WirelessStatus status;
    unsigned long long startTime;
    void *task;
    u8 endState;
    u8 pending;
    u8 timedOut;
    u8 unk_1b87[0x19];
} ParentSearch;

/* Sending the program to other consoles (the parent's side). */
typedef struct {
    u8 user[0x16];
    u8 macAddress[6];
    u16 playerNo;
} ChildInfo;

typedef struct {
    u16 state;
    u16 connectBmp;
    u16 requestBmp;
    u16 entryBmp;
    u16 downloadBmp;
    u16 bootableBmp;
    u16 rebootBmp;
    ChildInfo child[1];
    u8 segmentBuffer[0x10000];
    u8 unk_1002c[0x14];
    u8 commWork[0xb100];
    void *commWorkPtr;
    void *segmentPtr;
} ParentWork;

/* Screen fades, one per 2D engine. */
typedef struct {
    u8 unk_00[9];
    u8 active;
    u8 unk_0a[2];
} Fade;

typedef struct {
    Fade fades[2];
} FadeWork;

/* Text. A BgText covers BG0 of one 2D engine. */
typedef struct {
    void *resource;
    u32 unk4;
    u16 unk8;
} Font;

typedef struct CharCanvas {
    u8 *charBase;
    int width;
    int height;
    u32 bpp;
    u32 param;
    void *drawGlyph;
    void (*clear)(struct CharCanvas *canvas, int color);
    void *clearArea;
} CharCanvas;

typedef struct TextCanvas {
    CharCanvas *canvas;
    Font *font;
    int hSpace;
    int vSpace;
} TextCanvas;

typedef struct BgText {
    CharCanvas canvas;
    TextCanvas text;
    void *chars;
    void *task;
} BgText;

typedef struct {
    Font fonts[2];
    u8 objText[0x700];
    BgText bgText[2];
    void *objPool;
    void *fontFiles[2];
    u8 dirty[2];
} TextWork;

/* Keys and stylus. */
typedef struct {
    short x, y;
    u16 touch, extra;
} Touch;

typedef struct {
    Touch samples[5];
    Point point;
    Point lastPoint;
    u16 keyHeld;
    u16 keyDown;
    u16 keyRepeat;
    u16 keyUp;
    u8 penHeld : 1;
    u8 penDown : 1;
    u8 penRepeat : 1;
    u8 penUp : 1;
} InputWork;

/* The copy of sprite memory of both 2D engines. */
typedef struct {
    u8 bytes[8];
} ObjEntry;

typedef struct {
    ObjEntry entries[2][128];
    u8 unk_800[8];
    void *task;
} ObjBuffer;

typedef struct {
    u8 unk_00[4];
    void *pool;
    u8 unk_08[0x30];
    u8 unk_38;
    u8 unk_39[7];
} TaskList;

extern PanelWork *data_ov004_02293ac8;
extern void *data_ov004_02293b10;
extern void *data_ov004_02293b14;
extern WifiOptions data_ov004_02293b38;
extern ScreenArgs data_ov004_02293b40;
extern Work02293b50 *data_ov004_02293b50;
extern Work02293b54 *data_ov004_02293b54;
extern NameEntry *data_ov004_02293bb8;
extern PaletteCopy data_ov004_02293c20;
extern AccessPointSearch *data_ov004_02293c2c;
extern ParentSearch *data_ov004_02293c40;
extern ParentWork *data_ov004_02293c48;
extern FadeWork *data_ov004_02293c80;
extern TextWork *data_ov004_02293c84;
extern InputWork *data_ov004_02293c94;
extern ObjBuffer *data_ov004_02293cb0;
extern TaskList *data_ov004_02293cec;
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
extern void func_ov004_021f8b84(void);
extern int func_ov004_021f8be8(int sound);
extern int func_ov004_021fa81c(void);
extern int func_ov004_021fa838(void);
extern u16 func_ov004_021fae0c(void);
extern void func_ov004_021fae20(u16 value);
extern int func_ov004_021fc2ac(void);
extern void func_ov004_021fcc10(int value);
extern void func_ov004_021fcc30(int state);
extern void func_ov004_021fdd38(void *block);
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
