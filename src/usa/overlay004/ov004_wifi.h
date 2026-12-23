#ifndef OV004_WIFI_H
#define OV004_WIFI_H

/* Types and functions shared by the Wi-Fi settings program, the ARM code of
 * overlay 004 from 0x021e2ce8 to 0x02200b5c. Fields named unk_ or reserved are
 * not understood yet. Each function has the prototype of its definition. */

#include "ov004_setup_ui.h"
#include "ov004_setup_address.h"
#include "ov004_setup_dialog.h"
#include "ov004_setup_digits.h"
#include "ov004_setup_fade.h"
#include "ov004_setup_keyboard.h"
#include "ov004_setup_networks.h"
#include "ov004_setup_numpad.h"
#include "ov004_setup_profile.h"
#include "ov004_setup_slots.h"
#include "ov004_setup_text.h"
#include "ov004_setup_usbap.h"
#include "ov004_setup_wh.h"
#include "ov004_warp_params.h"
#include "ov004_aoss_params.h"

/* ---- The tools' own memory ---- */

/* A ring of free objects. */
typedef struct {
    u16 size;
    u8 head;
    u8 tail;
    void *items[1];
} UiPool;

typedef struct {
    UiNode first;
    UiNode last;
} UiList;

/* The sprites of one display. */
typedef struct {
    UiSprite sprites[32];
    UiSprite first;
    UiSprite last;
    UiList *list;
    UiPool *pool;
} UiSpriteScreen;

/* The tiles for text on sprites, per display. */
typedef struct {
    UiTiles blocks[32];
    UiTiles first;
    UiTiles last;
    UiList *list;
    UiPool *pool;
} UiTileScreen;

/* The copy of the sprite memory of both displays. */
typedef struct {
    UiOam oam[2][128];
    UiPool *pools[2];
    UiTask *task;
} OamWork;

/* A list of tasks. */
typedef struct {
    UiPool *pool;
    UiPool *removed;
    UiList *list;
    UiTask first;
    UiTask last;
    int capacity;
    u8 enabled;
    UiTask *tasks;
} TaskList;

/* A sprite cell in a cell file. */
typedef struct {
    u16 count;
    u16 unk_02;
    int offset;
} UiCell;

/* Text. */
typedef struct {
    Font fonts[2];
    UiCanvas spriteCanvases[32];
    UiCanvas canvases[2];
    UiPool *pool;
    void *fontFiles[2];
    u8 dirty[2];
} TextWork;

/* Keys and stylus. */
typedef struct {
    s16 x;
    s16 y;
    u16 touch;
    u16 extra;
} Touch;

typedef struct {
    Touch samples[5];
    UiPoint point;
    UiPoint lastPoint;
    u16 keyHeld;
    u16 keyDown;
    u16 keyRepeat;
    u16 keyUp;
    u8 penHeld : 1;
    u8 penDown : 1;
    u8 penRepeat : 1;
    u8 penUp : 1;
} InputWork;

typedef struct {
    u8 heap[0x90];
    void *handle;
    void *data;
    UiTask *task;
} SoundWork;

/* Copies a file that was read to the screen's memory. */
typedef void (*UiLoadFunc)(void *src, int offset, u32 size);

/* The program's own archive of files, read from the card. */
typedef struct {
    u8 unk_00[0x5c];
} Archive;

typedef struct {
    void *tables;
    void *slots[0x20];
    UiPool *pool;
    Archive archive;
    u16 lockId;
} FileWork;

/* An open file of the main program's card library. */
typedef struct {
    u8 unk_00[0x24];
    int top;
    int bottom;
    u8 unk_2c[0x1c];
} CardFile;

/* A palette copy that a task carries out. */
typedef struct {
    const void *src;
    void *dst;
} PaletteCopy;

/* A screen's map in memory, sent to the screen when it was changed. */
typedef struct {
    UiTask *task;
    u8 map[0x600];
    u8 dirty;
} MapCopy;

/* ---- The program ---- */

/* The console's Wi-Fi identity. */
typedef struct {
    u64 id;
    u64 firstId;
    u16 password;
    char check[2];
} ConsoleIdentity;

typedef struct {
    u32 low : 4;
    u32 flags : 28;
} WifiOptions;

/* What one screen tells the next one: two pairs of numbers. */
typedef struct {
    int extra[2];
    int args[2];
} ScreenArgs;

/* A message file: where each text starts, the texts, and the file itself. */
typedef struct {
    int *offsets;
    u8 *texts;
    u8 *file;
} MessageFile;

typedef struct {
    MessageFile files[8];
    UiPool *pool;
} MessageWork;

#define BAR_BUTTONS 2

/* The bar with up to two buttons that slides over the bottom of the screen;
 * result is the answer given. */
typedef struct {
    UiSprite *buttons[BAR_BUTTONS];
    UiSprite *frame;
    UiTask *slideTask;
    UiTask *task;
    u16 frames;
    s8 result;
    u8 layout;
    u8 locked;
    u8 active;
} ButtonBar;

/* The on-screen number pad. */
typedef struct {
    UiCanvas *canvases[4];
    UiOam *digits[10];
    UiOam *smallKeys[2];
    UiSprite *wideKeys[2];
    UiSprite *rows[4];
    UiSprite *cursorSprite;
    UiTask *task;
    u8 typed;
    s8 touched;
    s8 lit;
    s8 cursor;
    s8 previous;
    u8 heldFrames;
    u8 canDelete;
    u8 canType;
    u8 canConfirm;
    u8 deleteHeld;
} NumberPad;

/* The scroll bar. */
typedef struct {
    UiSprite *thumb;
    u32 reserved04[2];
    UiTask *task;
    UiPoint corner;
    UiPoint grabbedAt;
    u8 grabbedPosition;
    u8 length;
    u8 position;
    u8 size;
    u8 state;
    u8 event;
    u8 disabled;
} ScrollBar;

/* The signal strength in the corner of the top screen, and the sign that shows
 * that the program is busy. */
typedef struct {
    UiOam *oam;
    UiTask *task;
    s8 type;
} SignalIcon;

typedef struct {
    UiTask *task;
    UiOam *oam;
    u8 type;
    u8 frame;
} WaitIcon;

/* A message box with up to two buttons. */
typedef struct {
    UiSprite *panel;
    UiSprite *label;
    UiSprite *buttons[2];
    UiCanvas *canvas;       /* the text, drawn on `label` */
    UiTask *task;
    u16 timer;
    s8 brightness;
    s8 selected;
    u8 layout;
    u8 step;
    u8 dims;                /* whether the screen behind it is dimmed */
} Dialog;

/* The panel of three parts that slides in from the right. */
typedef struct {
    UiSprite *sprites[5];
    UiTask *task;
    u8 moving;
} SlidePanel;

/* The list of access points that were found. */
typedef struct {
    u8 ssid[0x20];
    u8 bssid[6];
    u16 linkLevel;
    u8 security;
    u8 joined;
} Network;

typedef struct {
    Network *networks;
    void *palette;
    void *map;
    void *background;
    UiOam *security[NETWORK_ROWS];
    UiOam *signal[NETWORK_ROWS];
    UiTask *scrollTask;
    UiTask *task;
    u16 maxScroll;
    u16 securityChars[SECURITY_KINDS];
    u16 signalChars[SIGNAL_LEVELS];
    s8 pressed;
    u8 visibleCount;
    u8 selected;
    u8 count;
    u8 confirmed;
    u8 delay;
    u8 scrolled;                /* the rows have moved, their background not yet */
    u8 disabled;
    u8 scrollRefused;
    u8 refused;
} NetworkList;

/* ---- Wireless ---- */

/* What the wireless library passes to its callbacks. */
typedef struct Callback {
    u16 apiid;
    u16 errcode;
    u16 commandId;
    u16 commandResult;
    u16 state;
} Callback;

/* The answer to measuring how busy a channel is. */
typedef struct {
    u16 apiid;
    u16 errcode;
    u16 commandId;
    u16 commandResult;
    u16 channel;
    u16 busyRatio;
} MeasureCallback;

typedef struct {
    u16 length;
    u16 rssi;
    u8 bssid[6];
    u16 ssidLength;
    u8 ssid[0x20];
    u16 capability;
    u16 unk_2e[7];
    u16 gameInfoLength;
    u16 elementCount;
    u8 elements[0x80];
} BssDesc;

typedef struct ScanCallback {
    u16 apiid;
    u16 errcode;
    u16 commandId;
    u16 commandResult;
    u16 state;
    u16 channel;
    u16 reserved;
    u16 bssCount;
    BssDesc *bss[16];
    u16 linkLevel[16];
} ScanCallback;

/* Searching for access points. */
typedef struct {
    u8 wirelessWork[0xf00];
    u8 scanBuf[0x400];
    Network found[NETWORK_MAX];
    ScanParam scan;
    WirelessStatus status;
    u8 stopped;
} AccessPointSearch;

/* The settings being edited: the console's three connections, a spare one,
 * and the one on the screens. */
typedef struct {
    StoredProfile pages[4];
    WifiProfile current;
    u16 crcTable[0x100];
} WirelessSettings;

/* What the console's settings say about its owner (OSOwnerInfo in the SDK). */
typedef struct {
    u8 language;
    u8 favoriteColor;
    u8 birthMonth;
    u8 birthDay;
    u16 nickName[10];
    u16 nickNameLength;
    u16 comment[26];
    u16 commentLength;
} OwnerInfo;

/* Sending the program to other consoles (the parent's side). */

/* What a console says about its owner (MBUserInfo in the SDK). */
typedef struct {
    u8 favoriteColor : 4;
    u8 playerNo : 4;
    u8 nameLength;
    u16 name[10];
} ConsoleInfo;

typedef struct {
    ConsoleInfo user;
    u8 macAddress[6];
    u16 playerNo;
} ChildInfo;

/* How far the sending is, and which consoles have reached each step (one bit
 * per console). */
typedef struct {
    u16 state;
    u16 connectBmp;
    u16 requestBmp;
    u16 entryBmp;
    u16 downloadBmp;
    u16 bootableBmp;
    u16 rebootBmp;
} ParentStatus;

typedef struct {
    ParentStatus status;
    ChildInfo child[1];
    u8 segmentBuffer[0x10000];
    u8 unk_1002c[0x14];
    u8 commWork[0xb100];
    void *commWorkPtr;
    void *segmentPtr;
    u8 unk_1b148[0x18];
    WhWork wireless;
} ParentWork;

/* Sending the game to another console, then sharing data with it. */
typedef struct {
    u16 command;
    u16 block;
    u8 data[0x40];
} Packet;

typedef struct {
    u8 data[0x40];
} LinkPacket;

/* The program that is sent to the other console, for the library's list
 * (MBGameRegistry in the SDK). */
typedef struct {
    const char *programPath;
    const u16 *name;
    const u16 *introduction;
    const char *iconPath;
    const char *palettePath;
    u32 ggid;
    u8 maxPlayers;
} GameInfo;

/* What the caller hands over: the same, with the number of this console's
 * language in place of the players. */
typedef struct {
    const char *programPath;
    const u16 *name;
    const u16 *introduction;
    const char *iconPath;
    const char *palettePath;
    u32 ggid;
    u8 id;
} ShareParams;

/* States of the link to the other console. */
enum {
    LINK_START = 1,         /* nothing has begun */
    LINK_SEARCH = 3,
    LINK_FOUND = 5,         /* a console asks for the program */
    LINK_JOINING = 8,       /* waiting for the program sent to answer */
    LINK_JOINED = 9,
    LINK_SENDING = 10,
    LINK_SENT = 11,
    LINK_DONE = 12,
    LINK_LEFT = 13,         /* the console found is gone before the download */
    LINK_STOPPED = 20,
    LINK_BREAK_OFF = 21,
    LINK_BROKEN_OFF = 23,   /* after LINK_BREAK_OFF, or a download that stopped */
    LINK_END = 24,
    LINK_ENDED = 26,        /* after LINK_END: the wireless is off again */
    LINK_FAIL = 27,
    LINK_FAILED = 29,       /* after LINK_FAIL: the wireless is off again */
    LINK_UNKNOWN = 31,
    LINK_CLOSED = 34
};

typedef struct {
    u8 sendBuffer[0x100];
    Packet received[2];
    u8 unk_188[0x78];
    u16 sequence;
    u16 command;
    u32 retries;
    int hasReceived[16];
    u8 unk_248[0x400];
    u16 tgid;
    u16 channel;
    u8 savedSettings[0x404];
    u8 myInfo[0x40];
    u8 state;
    u8 prevState;
    u8 id;
    u8 connected;
    int packetCount;
    u32 attempts;
    u32 timer;
    ChildInfo *children[1];
    LinkPacket *packets;
    u8 unk_aa8[4];
    u8 request;
    u8 unk_aad[3];
    Packet *sendPacket;
    GameInfo game;
} ShareWork;

/* Moving the connection settings to another console. */

typedef struct {
    u8 link[0x1e280];
    ConsoleInfo consoleInfo;
    u8 reserved1e296[2];
    void (*callback)(int event);
    UiTask *task;
    u8 missedEvent;         /* something happened while there was no callback */
    u8 closing;
} SettingsMove;

/* ---- Variables ---- */

extern ButtonBar *data_ov004_02293868;
extern UiSprite **data_ov004_022938b0;  /* four sprites */
extern void *data_ov004_022938b4;
extern NumberPad *data_ov004_022938c0;
extern WifiOptions data_ov004_022938d8;
extern ScreenArgs data_ov004_022938e0;
extern MessageWork *data_ov004_022938f0;
extern WarpStatus *data_ov004_022938f8;
extern MessageFile *data_ov004_022938fc;
extern SettingsMove *data_ov004_022938f4;
extern NetworkList *data_ov004_02293954;
extern MapCopy *data_ov004_022939bc;
extern PaletteCopy data_ov004_022939c0;
extern ScrollBar *data_ov004_022939c8;
extern AccessPointSearch *data_ov004_022939cc;
extern WirelessSettings *data_ov004_022939d0;
extern SoundWork *data_ov004_022939d4;
extern SlidePanel *data_ov004_022939dc;
extern Dialog *data_ov004_022939e4;
extern ParentWork *data_ov004_022939e8;
extern ShareWork *data_ov004_02293a0c;
extern FileWork *data_ov004_02293a10;
extern UiSpriteScreen *data_ov004_02293a14;
extern UiCell *data_ov004_02293a18[];
extern TextWork *data_ov004_02293a24;
extern void *data_ov004_02293a28;       /* the heap */
extern InputWork *data_ov004_02293a34;
extern OamWork *data_ov004_02293a50;
extern UiTileScreen *data_ov004_02293a54;
extern TaskList *data_ov004_02293a8c;
extern SignalIcon *data_ov004_022938b8;
extern WaitIcon *data_ov004_02293864;

extern const UiRect data_ov004_022097f0;        /* the whole screen */

/* ---- Main program ---- */

/* Remainder and quotient. */
extern int func_0208bca0(int numer, int denom);
extern int func_0208bcf8(int numer, int denom);
/* Interrupts: enable and disable by mask; both return the mask before. */
extern u32 func_020904f4(u32 mask);
extern u32 func_0209053c(u32 mask);
extern void func_02091680(u32 milliseconds);
/* Writes a piece of memory out of the cache. */
extern void func_0209281c(void *addr, u32 size);
/* Stops the program. */
extern void func_02093b08(void);
/* Fill and copy: by halfword, by word, by byte. */
extern void func_02094398(int value, void *dst, u32 size);
extern void func_020943b0(const void *src, void *dst, u32 size);
extern void func_02094410(int value, void *dst, u32 size);
extern void func_0209445c(const void *src, void *dst, u32 size);
extern void func_02094500(void *dst, u8 value, u32 size);
extern void func_02094688(const void *src, void *dst, u32 size);
extern void Copy32(const void *src, void *dst, int size);
extern void Fill32(int value, void *dst, int size);
/* Formats text in 16-bit characters. */
extern int func_020aecb0(u16 *dst, u32 size, const u16 *format, ...);
extern int OS_SPrintf(char *dst, const char *format, ...);

/* Copies to the screens' memory: palettes, characters, maps, sprites. */
extern void func_0208f700(void *src, int offset, u32 size);
extern void func_0208f768(void *src, int offset, u32 size);
extern void func_0208f7d0(void *src, int offset, u32 size);
extern void func_0208fa40(void *src, int offset, u32 size);
extern void func_0208faa8(void *src, int offset, u32 size);
extern void func_0208fb10(void *src, int offset, u32 size);
extern void func_0208fb78(void *src, int offset, u32 size);
extern void func_0208fc48(void *src, int offset, u32 size);
extern void func_0208fca8(void *src, int offset, u32 size);
extern void func_0208fdcc(void *src, int offset, u32 size);
extern void func_0208fe34(void *src, int offset, u32 size);
extern void func_0208fe9c(void *src, int offset, u32 size);
extern void func_0208ff04(void *src, int offset, u32 size);

/* Wireless library: everything answers through a callback. */
extern int func_0209e828(void (*callback)(Callback *callback), u32 aid);
extern int func_0209ecd4(void (*callback)(Callback *callback));
extern int func_0209ed1c(void (*callback)(WMStartParentCallback *callback));
extern int func_0209edec(void (*callback)(Callback *callback), WMParentParam *param);
extern int func_0209eef4(void (*callback)(Callback *callback));
extern int func_0209ef3c(void (*callback)(Callback *callback));
extern int func_0209ef7c(void *work, void (*callback)(Callback *callback), int dma);
extern int func_0209f128(void (*callback)(Callback *callback));
extern int func_0209f310(void (*callback)(WMStartMPCallback *callback), void *recvBuffer, int recvSize,
                         void *sendBuffer, u16 sendSize, u16 frequency);
extern int func_020a0504(void *keySharing);
extern int func_020a0510(void *keySharing, int port);
extern int func_020a053c(void (*callback)(MeasureCallback *callback), int edThreshold, int carrierSense,
                         int channel, u16 time);
extern int func_020a0800(void (*callback)(Callback *callback), int mode, void *key);
extern void func_020a38f8(void);

/* ---- Overlay 004 ---- */

#include "ov004_wifi_functions.h"

#endif
