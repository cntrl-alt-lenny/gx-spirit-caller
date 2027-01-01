#ifndef OV004_WIFI_H
#define OV004_WIFI_H

#include "game/thread_sleep.h"
#include "game/ov004_values.h"
#include "game/runtime_math.h"
#include "game/display_load.h"
#include "game/dwc_console_id.h"
#include "game/sound_handle.h"
#include <nitro/gx_load.h>
#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include <nitro/os_format.h>
#include <nitro/os_irq.h>

/* Types and data for the Wi-Fi settings program, the ARM code of overlay 4
 * from 0x021e2efc to 0x02200dbc. Its functions are declared in
 * src/overlay004/ov004_wifi_functions.h. */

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

/* The banks of video memory by use. */
typedef struct {
    int bg;
    int obj;
    int bgExtPltt;
    int objExtPltt;
    int tex;
    int texPltt;
    int clearImage;
    int subBg;
    int subObj;
    int subBgExtPltt;
    int subObjExtPltt;
    int arm7;
    int lcdc;
} VideoBanks;

typedef void (*IrqHandler)(void *);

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

/* The size of a display's text layer, in tiles. */
typedef struct {
    u16 width;
    u16 height;
} CanvasSize;

/* Keys and stylus. */
typedef struct {
    s16 x;
    s16 y;
    u16 touch;
    u16 invalid;
} Touch;

#define TOUCH_SAMPLES 5

typedef struct {
    Touch samples[TOUCH_SAMPLES];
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

#include "game/sound_archive.h"

typedef struct {
    SndArc archive;
    SndHandle handle;
    void *data;
    UiTask *task;
} SoundWork;

/* Copies a file that was read to the screen's memory. */
typedef void (*UiLoadFunc)(const void *src, unsigned int offset, unsigned int size);

/* The program's own archive of files, read from the card: room for the FSArchive of
 * <nitro/fs_archive.h>, which cannot be included beside this u32. */
typedef struct FSArchive {
    u8 unk_00[0x5c];
} Archive;

typedef struct {
    void *tables;
    void *slots[32];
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

/* A palette to be sent to the screen. */
typedef struct {
    const void *src;
    void *dst;
} PaletteCopy;

/* Bytes of a map as far as it is seen (32 by 24 tiles) and of a row of it. */
#define SCREEN_MAP_SIZE 0x600
#define SCREEN_MAP_ROW 0x40

/* A screen's map in memory, sent to the screen when it was changed. */
typedef struct {
    UiTask *task;
    u8 map[SCREEN_MAP_SIZE];
    u8 dirty;
} MapCopy;

/* ---- The program ---- */

/* The console's Wi-Fi identity. */
typedef DwcConsoleId ConsoleIdentity;

typedef struct {
    u32 startMode : 4;
    u32 flags : 28;
} WifiOptions;

/* What one screen tells the next one: what to do with the steps and the button bar, and two numbers
 * with a meaning of their own. */
typedef struct {
    int entry[2];
    int args[2];
} ScreenArgs;

#define MESSAGE_FILES 8

/* A message file: where each text starts, the texts, and the file itself. */
typedef struct {
    int *offsets;
    u8 *texts;
    u8 *file;
} MessageFile;

typedef struct {
    MessageFile files[MESSAGE_FILES];
    UiPool *pool;
} MessageWork;

#define UI_TEXT_COLOR 2
#define BAR_BUTTONS 2
#define BAR_STEP 4              /* pixels it slides in a frame */
#define CURSOR_PARTS 4
#define TITLE_SIZE 0xc0         /* three rows of a map */

/* The bar with up to two buttons that slides over the bottom of the screen. */
typedef struct {
    UiSprite *buttons[BAR_BUTTONS];
    UiSprite *frame;
    UiTask *slideTask;
    UiTask *task;
    u16 frames;
    s8 result;
    u8 layout;
    u8 locked;
    u8 closing;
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
    u8 result;                      /* digit, command or pad state */
    s8 touched;
    s8 lit;
    s8 cursor;
    s8 previous;
    u8 heldFrames;
    u8 canDelete;
    u8 canType;
    u8 canAdvance;
    u8 deleteHeld;
} NumberPad;

/* The parts of a scroll bar that the stylus can touch. */
enum {
    SCROLL_PART_NONE,
    SCROLL_PART_THUMB,
    SCROLL_PART_ARROW_UP,
    SCROLL_PART_ARROW_DOWN,
    SCROLL_PART_TRACK
};

/* What the stylus does with it. */
enum {
    SCROLL_IDLE,
    SCROLL_DRAGGED,
    SCROLL_ARROW_UP,
    SCROLL_ARROW_DOWN
};

/* What it reports to its screen. */
enum {
    SCROLL_EVENT_NONE,
    SCROLL_EVENT_GRABBED,
    SCROLL_EVENT_DRAGGED,
    SCROLL_EVENT_MOVED,             /* let go, or the track was touched */
    SCROLL_EVENT_UP,
    SCROLL_EVENT_UP_RELEASED,
    SCROLL_EVENT_DOWN,
    SCROLL_EVENT_DOWN_RELEASED
};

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

/* The bar on the upper screen with the three steps and the arrows between them. */
#define STEP_ENTRIES 5
#define STEP_BAR_SPEED 8        /* pixels in a frame */

typedef struct {
    UiSprite *sprites[STEP_ENTRIES];
    UiTask *task;
    u8 closing;
} StepBar;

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
    void *map;
    void *litPalettes;
    UiCanvas *canvas;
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

#include "game/owner_info.h"
#include "game/wm_scan.h"

/* Searching for access points. */
typedef struct {
    u8 wirelessWork[0xf00];
    u8 scanMemory[0x400];
    Network found[NETWORK_MAX];
    ScanRequest scan;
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

/* Sending the program to other consoles (the parent's side). */

/* What a console says about its owner. */
typedef struct {
    u8 colour : 4;
    u8 consoleNumber : 4;
    u8 nameChars;
    u16 displayName[10];
} PlayerLabel;

typedef struct {
    PlayerLabel label;
    u8 address[6];
    u16 consoleNumber;
} DownloadPeer;

/* DownloadProgress.state. */
enum {
    DOWNLOAD_OFF,
    DOWNLOAD_READY,
    DOWNLOAD_OFFERED,           /* consoles may join and ask for the program */
    DOWNLOAD_RUNNING,
    DOWNLOAD_BOOTING,           /* the consoles were told to start the program */
    DOWNLOAD_DONE,
    DOWNLOAD_CANCELLED,
    DOWNLOAD_FAILED
};

/* What Ov004_GetMbChildState returns: the step that one console has reached. */
enum {
    RECEIVER_NONE,
    RECEIVER_CONNECTED,
    RECEIVER_REQUESTING,
    RECEIVER_ACCEPTED,
    RECEIVER_DOWNLOADING,
    RECEIVER_READY,
    RECEIVER_STARTED
};

/* For Ov004_GetMbChildBitmap: the bitmaps of DownloadProgress in their order. */
enum {
    BITMAP_CONNECTED,
    BITMAP_REQUESTING,
    BITMAP_ACCEPTED,
    BITMAP_DOWNLOADING,
    BITMAP_READY,
    BITMAP_STARTED
};

/* How far the sending is, and which consoles have reached each step (one bit
 * per console). */
typedef struct {
    u16 state;
    u16 connected;
    u16 requesting;
    u16 accepted;
    u16 downloading;
    u16 readyToStart;
    u16 started;
} DownloadProgress;

typedef struct {
    DownloadProgress status;
    DownloadPeer child[1];
    u8 fileStorage[0x10000];
    u8 unk_1002c[0x14];
    u8 hostStorage[0xb100];
    void *hostMemory;
    void *fileData;
    u8 unk_1b148[0x18];
    RadioSession wireless;
} DownloadHost;

/* Sending the game to another console, then sharing data with it. */
typedef struct {
    u16 command;
    u16 block;
    u8 data[0x40];
} Packet;

typedef struct {
    u8 data[0x40];
} LinkPacket;

/* The program sent to the other console. */
#include "game/mb_program.h"

#include "game/ov004_move_options.h"

/* ShareWork.state: the link to the other console. */
enum {
    MOVE_LINK_START = 1,            /* nothing has begun */
    MOVE_LINK_CHANNEL = 2,          /* looks for a quiet channel */
    MOVE_LINK_OFFER = 3,            /* begins to offer the program */
    MOVE_LINK_SEARCH = 4,           /* waits for a console */
    MOVE_LINK_FOUND = 5,            /* a console asks for the program */
    MOVE_LINK_DOWNLOADING = 6,
    MOVE_LINK_DOWNLOADED = 7,
    MOVE_LINK_JOINING = 8,          /* waiting for the program sent to answer */
    MOVE_LINK_JOINED = 9,
    MOVE_LINK_SENDING = 10,
    MOVE_LINK_SENT = 11,
    MOVE_LINK_DONE = 12,
    MOVE_LINK_LEFT = 13,            /* the console found is gone before the download */
    MOVE_LINK_CANCEL = 16,          /* stopped before the download; goes to MOVE_LINK_START */
    MOVE_LINK_CANCELLING = 17,
    MOVE_LINK_DOWNLOAD_LOST = 18,   /* the console is gone during the download */
    MOVE_LINK_STOPPING = 19,
    MOVE_LINK_STOPPED = 20,
    MOVE_LINK_BREAK_OFF = 21,
    MOVE_LINK_BREAKING_OFF = 22,
    MOVE_LINK_BROKEN_OFF = 23,      /* after MOVE_LINK_BREAK_OFF, or a download that stopped */
    MOVE_LINK_END = 24,
    MOVE_LINK_ENDING = 25,
    MOVE_LINK_ENDED = 26,           /* after MOVE_LINK_END: the wireless is off again */
    MOVE_LINK_FAIL = 27,
    MOVE_LINK_FAILING = 28,
    MOVE_LINK_FAILED = 29,          /* after MOVE_LINK_FAIL: the wireless is off again */
    MOVE_LINK_UNKNOWN = 31,
    MOVE_LINK_CLOSE = 32,
    MOVE_LINK_CLOSING = 33,
    MOVE_LINK_CLOSED = 34
};

/* ShareWork.request: what happens when the link is back at MOVE_LINK_START. */
enum {
    MOVE_REQUEST_NONE,
    MOVE_REQUEST_START,
    MOVE_REQUEST_CLOSE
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
    u16 groupId;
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
    DownloadPeer *children[1];
    LinkPacket *packets;
    u8 unk_aa8[4];
    u8 request;
    u8 unk_aad[3];
    Packet *sendPacket;
    MbProgram game;
} ShareWork;

/* Moving the connection settings to another console. */

typedef struct {
    u8 link[0x1e280];
    PlayerLabel consoleInfo;
    u8 reserved1e296[2];
    void (*callback)(int event);
    UiTask *task;
    u8 missedEvent;         /* something happened while there was no callback */
    u8 closing;
} SettingsMove;

/* ---- Variables ---- */

extern ButtonBar *gOv004_ButtonBar;
extern UiSprite **gOv004_Cursor;             /* four sprites */
extern void *gOv004_Title;
extern NumberPad *gOv004_NumberPad;
extern WifiOptions gOv004_Options;
extern ScreenArgs gOv004_ScreenArgs;
extern MessageWork *gOv004_MessageFiles;
extern WarpStatus *gOv004_WarpStatus;
extern MessageFile *gOv004_Messages;
extern SettingsMove *gOv004_SettingsMove;
extern NetworkList *gOv004_AccessPoints;
extern MapCopy *gOv004_Map;
extern PaletteCopy gOv004_PaletteCopy;
extern ScrollBar *gOv004_ScrollBar;
extern AccessPointSearch *gOv004_NetworkSearch;
extern WirelessSettings *gOv004_Settings;
extern SoundWork *gOv004_Sound;
extern StepBar *gOv004_StepBar;
extern Dialog *gOv004_SetupDialog;
extern DownloadHost *gOv004_MbWork;
extern ShareWork *gOv004_MoveWork;
extern FileWork *gOv004_Files;
extern UiSpriteScreen *gOv004_Sprites;
extern UiCell *gOv004_Cells[];
extern TextWork *gOv004_Text;
extern void *gOv004_Heap;
extern InputWork *gOv004_Input;
extern OamWork *gOv004_Oam;
extern UiTileScreen *gOv004_Tiles;
extern TaskList *gOv004_TaskLists;
extern VideoBanks gOv004_OldVideoBanks;     /* as the game had them */
extern SignalIcon *gOv004_SignalIcon;
extern WaitIcon *gOv004_WaitIcon;

extern const u16 gOv004_CanvasFirstTiles[2];
extern const CanvasSize gOv004_CanvasSizes[];
extern const UiRect gOv004_WholeScreen;

/* ---- Tables and texts ---- */

extern const UiPoint gOv004_WaitIconPosition;
extern const UiPoint gOv004_BarCorner;
extern const UiPoint gOv004_BarButtonCorners[];
extern const u8 gOv004_BarButtonCells[][BAR_BUTTONS];
extern const u8 gOv004_BarButtonPlaces[][BAR_BUTTONS];
extern const UiPoint gOv004_SignalIconPosition;
extern const u8 gOv004_SignalIconCells[][4];
extern const u8 gOv004_StepCells[][STEP_ENTRIES];
extern const u8 gOv004_StepPalettes[][STEP_ENTRIES];
extern const UiPoint gOv004_StepPositions[STEP_ENTRIES];
extern const char *gOv004_TitlePaths[];
extern u8 gOv004_TopMessageOpen;
extern u8 gOv004_AossDone;
extern AossParams *gOv004_Aoss;
extern u8 gOv004_Language;
extern u8 gOv004_ProgramEnded;
extern int gOv004_HeapMemory;
extern UiScreenFunc gOv004_Screen;
extern void *gOv004_TopPicture;
extern IrqHandler gOv004_OldVBlankHandler;      /* as the game had them */
extern u32 gOv004_OldIrqMask;

/* ---- Main program ---- */

/* Remainder. */
extern int FX_ModS32(int numer, int denom);
/* Stops the program. */
extern void OS_HaltForever(void);
/* Copies by byte; the other fills and copies are in <nitro/mi.h>. */
extern void MI_CpuCopyBytes(const void *src, void *dst, u32 size);
/* Formats text in 16-bit characters. */
extern int swprintf(u16 *dst, u32 size, const u16 *format, ...);

/* Copy character data to background 1 of the sub engine. */
extern void GXS_LoadBG1Char(const void *src, unsigned int offset, unsigned int size);

/* Wireless library: everything answers through a callback. */
extern int WM_Disconnect(WmCallback callback, u32 aid);
extern int WM_EndParent(WmCallback callback);
extern int WM_StartParent(WmCallback callback);
extern int WM_SetParentParameter(WmCallback callback, struct WmParentParameter *param);
extern int WM_End(WmCallback callback);
/* ScanRequest has this layout up to unk34; the copied padding from 0x36 on are not part of it. */
struct WcmScanParam;
extern int WM_Reset(WmCallback callback);
extern int WM_StartScanEx(WmCallback callback, struct WcmScanParam *param);
extern int WM_Initialize(void *buffer, WmCallback callback, int dma);
extern int WM_EndMP(WmCallback callback);
extern int WM_StartMP(WmCallback callback, void *recvBuffer, int recvSize,
                      void *sendBuffer, u16 sendSize, u16 frequency);
extern int WM_EndKeySharing(struct WmDataSharing *keySharing);
extern int WM_StartKeySharing(struct WmDataSharing *sharing, int port);
extern int WM_MeasureChannel(WmCallback callback, int edThreshold, int carrierSense, int channel,
                             u16 time);
extern int WM_SetWEPKey(WmCallback callback, int mode, void *key);
extern void Mb_EndParent(void);

/* Each table ends on a word boundary. Only values are indexed or compared. */
typedef struct { u8 values[7]; u8 pad[1]; } UiBarCounts;
typedef struct { u8 values[5]; u8 pad[3]; } UiDialogCounts;
typedef struct { u8 values[10]; u8 pad[2]; } UiDigitCodes;
typedef struct { u16 values[12]; u16 pad[2]; } UiKeyLabels;
typedef struct { u8 values[6]; u8 pad[2]; } UiLanguageBytes;
typedef struct { s8 values[6]; s8 pad[2]; } UiLanguagePositions;
typedef struct { u8 values[6]; u8 pad[2]; } UiMacAddress;
typedef struct { u8 values[2]; u8 pad[2]; } UiPair;
typedef struct { u8 values[3]; u8 pad[1]; } UiTriple;
typedef struct { u8 values[8]; u8 pad[4]; } UsbConnectorId;

extern const UiBarCounts gOv004_BarButtonCounts;
extern const UiLanguagePositions gOv004_EraseSlotDigitPlaces;
extern const UiPair gOv004_KeyboardButtonCells;
extern const UiPair gOv004_KeyboardButtonCodes;
extern const UiPair gOv004_KeyboardButtonPalettes;
extern const UiPair gOv004_KeyPalettes;
extern const UiLanguageBytes gOv004_LanguageLetters;
extern const UiLanguagePositions gOv004_ManualSetupDigitPlaces;
extern const UiMacAddress gOv004_NoUsbConnectorMac;
extern const UiPair gOv004_NumberPadButtonCells;
extern const UiPair gOv004_NumberPadButtonCodes;
extern const UiPair gOv004_NumberPadButtonPalettes;
extern const UiKeyLabels gOv004_NumberPadCharacters;
extern const UiDigitCodes gOv004_NumberPadCodes;
extern const UiPair gOv004_NumberPadKeyPalettes;
extern const UiPair gOv004_NumberPadSmallKeyCells;
extern const UiPair gOv004_NumberPadSmallKeyCodes;
extern const UiTriple gOv004_OptionsMenuPalettes;
extern const UiTriple gOv004_SecurityCells;
extern const UiDialogCounts gOv004_SetupDialogButtonCounts;
extern const UiLanguagePositions gOv004_SlotMenuDigitPlaces;
extern const UiPair gOv004_TaskCapacities;
extern const UiLanguageBytes gOv004_TestErrorFonts;
extern const UiPair gOv004_TextEntryMessages;
extern const UiPair gOv004_TextEntryRows;
extern const UsbConnectorId gOv004_UsbConnectorName;
extern const UiTriple gOv004_WaitIconPalettes;
extern const UiArea gOv004_NamedMessageBox;
extern const UiArea gOv004_MessageBox;
extern const UiArea gOv004_SlotSettingsItemArea;
extern const UiArea gOv004_SlotSettingsYesArea;
extern const UiArea gOv004_SlotSettingsNoArea;
/* Four visible rows and five more rows of scroll. */
typedef struct { u8 values[9]; u8 pad[3]; } UiSettingsRows;
extern const UiSettingsRows gOv004_SlotSettingsLineItems;
extern const UiSettingsRows gOv004_SlotSettingsMapShifts;
extern const u8 gOv004_SlotSettingsItemLines[12];
extern const int gOv004_TextFlags[6];
extern const UiPoint gOv004_OptionsMenuPicturePosition;
extern const UiPoint gOv004_BarButtonSize;
extern const ScanRequest gOv004_NetworkScanParams;
extern const ScanRequest gOv004_UsbScanParams;
extern const UiTriple gOv004_ScrollThumbCells;
extern const UiTriple gOv004_ScrollThumbHeights;
typedef struct { u8 bytes[4]; } WpaTag;
extern const WpaTag gOv004_WpaElementStart;
extern const UiMacAddress gOv004_NoNetworkMac;

#endif
