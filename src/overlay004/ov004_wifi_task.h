/* ov004_wifi_task.h: the task that goes through a visit to Nintendo Wi-Fi Connection.
 *
 * It runs alongside Ov004_UpdateWifiScene. Each state indexes gOv004_WifiStates. */
#ifndef OV004_WIFI_TASK_H_
#define OV004_WIFI_TASK_H_

#include "game/ov004_core.h"

typedef unsigned long long u64;

/* Indices for WifiTask.state. */
enum {
    WIFI_USER_INFO_ERASED,
    WIFI_ESRB_NOTICE,
    WIFI_ASK_TO_SAVE,
    WIFI_CHECK_CONSOLE,
    WIFI_USER_INFO_DIFFERS,         /* the card belongs to another console */
    WIFI_ASK_TO_UPDATE,
    WIFI_FRIEND_CODE_CHANGES,
    WIFI_ASK_AGAIN_TO_UPDATE,
    WIFI_ASK_TO_CONNECT,
    WIFI_CONNECT,
    WIFI_CONNECT_FIRST_TIME,
    WIFI_SAVE_USER_INFO,
    WIFI_USER_INFO_SAVED,
    WIFI_WAIT_THEN_LEAVE,
    WIFI_WAIT_EIGHT_FRAMES_THEN_LEAVE,
    WIFI_START_LOGIN,
    WIFI_WAIT_FOR_LOGIN,
    WIFI_NAME_REFUSED,
    WIFI_FORMAT_FRIEND_CODE,
    WIFI_UPDATE_FRIENDS = 23,
    WIFI_SEARCH_MENU,
    WIFI_NO_FRIENDS,
    WIFI_SEARCH = 27,
    WIFI_WAIT_FOR_FRIEND,
    WIFI_CHOOSE_FRIEND,
    WIFI_CONNECT_TO_FRIEND,
    WIFI_CANCELLED,
    WIFI_EXCHANGE,
    WIFI_EXCHANGE_FOR_NEXT_DUEL,
    WIFI_DISCONNECT,
    WIFI_WAIT,
    WIFI_ASK_TO_DISCONNECT,
    WIFI_LEAVE_FOR_DUEL,
    WIFI_WAIT_THEN_MENU,
    WIFI_ERROR,
    WIFI_FATAL_ERROR,
    WIFI_LEAVE
};

/* The texts for Ov004_GetWifiText; those before are errors. */
enum {
    WIFI_TEXT_ERASED = 13,
    WIFI_TEXT_CONNECT,
    WIFI_TEXT_SAVE,
    WIFI_TEXT_SAVED,
    WIFI_TEXT_DIFFERS,
    WIFI_TEXT_UPDATE,
    WIFI_TEXT_UPDATE_AGAIN,
    WIFI_TEXT_CONNECTING,
    WIFI_TEXT_NAME_REFUSED,
    WIFI_TEXT_DISCONNECT,
    WIFI_TEXT_DISCONNECTING,
    WIFI_TEXT_DISCONNECTED,
    WIFI_TEXTS
};

/* What this console says about itself, for a search. */
typedef struct {
    int isUsed;
    u8 id;                          /* in the library */
    u8 isText;
    char name[0x10];
    int value;                      /* 0x18 */
    int unk1c[3];
} SearchKey;                        /* 0x28 bytes */
enum { KEY_DUEL_TYPE, KEY_WORLD, KEY_LEVEL, KEY_LIMIT_OFF, KEY_ALL_WORLD, SEARCH_KEYS };
#define ANY_LEVEL 1000              /* is added to the level in the key */

/* The friends that are connected. func_02033c74 asks for a few in each frame. */
enum { FRIEND_OFFLINE, FRIEND_BUSY = 2, FRIEND_WAITS = 6 };     /* FriendStatus.state */
typedef struct {
    s8 friend;                      /* the number of the record */
    u8 state;
    u8 maxPlayers;
    u8 players;
} FriendStatus;
typedef struct {
    u8 nameLanguage;
    char name[0x17];
    u32 looks;                      /* LOOKS_... */
} FriendIntroduction;               /* what a console tells its friends */
typedef struct {
    FriendIntroduction text;
    char unk1c[0xe4];
    int isReceived;                 /* 0x100 */
} FriendDetails;                    /* 0x104 bytes */
typedef struct {
    u8 isOn;
    s8 next;
    s8 perFrame;
    s8 count;
    int wait;
    int interval;
    FriendStatus *status;
    FriendDetails *details;
} FriendWatch;                      /* 0x14 bytes */

typedef struct {
    char node[0x30];                /* for func_02031c1c and func_02031d0c */
    int state;                      /* 0x30: WIFI_... */
    int unk34;
    int isNew;                      /* the state has just begun */
    u32 frame;                      /* 0x3c: of the state */
    int nextState;                  /* after WIFI_WAIT */
    u32 waitFrames;
    int errorText;                  /* 0x48: for Ov004_GetWifiText */
    int unk4c;
    char text[0x200];               /* 0x50: an error, or the player's friend code */
    int unk250;
    int isLoginDone;                /* 0x254 */
    int isMatching;                 /* 0x258: the library has accepted the search */
    int unk25c;
    s8 friend;                      /* 0x260: to connect to */
    s8 unk261, unk262, unk263;
    char unk264[0x18];
    SearchKey keys[SEARCH_KEYS];    /* 0x27c */
    FriendWatch watch;              /* 0x344 */
    FriendStatus status[MAX_FRIENDS];       /* 0x358 */
    FriendDetails details[MAX_FRIENDS];     /* 0x448 */
} WifiTask;                         /* 0x4138 bytes */
extern WifiTask *gOv004_WifiTask;

/* Nothing but the parts that this overlay uses. func_0203268c gives the object. */
#define SESSION_LOGGED_IN 1
#define SESSION_FRIENDS_CHANGED 0x100       /* they have to be saved */
#define SESSION_UPDATES_FRIENDS 0x200
#define SESSION_MATCH_ENDED 0x1000
#define SESSION_MATCH_FOUND 0x2000
typedef struct {
    char unk000[0xe7c];
    FriendKey *friends;
    int error;                      /* 0xe80 */
    int errorCode;
    int errorType;                  /* 0xe88 */
    char unke8c[0x20];
    int friendCount;                /* 0xeac */
    int unkeb0;
    u32 flags;                      /* 0xeb4: SESSION_... */
    int nameState;                  /* 0xeb8: 2: the name was refused */
} WifiSession;
/* WifiSession.error */
enum { ERROR_FRIEND_10 = 10, ERROR_FRIEND_11, ERROR_FRIEND_12, ERROR_FRIEND_FULL };

/* Tasks */
/* Only the size is forwarded to the allocator. */
extern int func_02031d80(int size, int unused1, int unused2);
extern u64 func_02031c1c(void *task, u64 flags, void (*run)(WifiTask *), void (*end)(void));
extern void func_02031d0c(void *task);                          /* ends it */
extern void func_02034754(void *memory, int size);              /* clears it */
extern void func_0203473c(void);             /* ends main's own task for the link */

/* Main's part of the Wi-Fi library, the session */
extern WifiSession *func_0203268c(void);
extern int func_02032e8c(WifiSession *session, WifiUserRecord *userData);          /* takes it */
extern int func_02032ec4(WifiSession *session, WifiUserRecord *userData);          /* gives it */
extern int func_02032efc(WifiSession *session, int index, FriendKey *key);      /* takes it */
extern void func_02032fc8(WifiSession *session, void (*callback)(void));
extern void func_02032fe4(WifiSession *session, int (*rate)(int candidate));
extern void func_0203301c(WifiSession *session, void (*onLogin)(void));
extern int func_0203309c(WifiUserRecord *userData, u32 gameCode);  /* checks it; 1: made anew */
extern int func_020331f8(WifiSession *session);                 /* record for this console? */
extern int func_0203320c(WifiSession *session);                 /* was it ever connected? */
extern void func_02033278(WifiSession *session);                /* makes the user data anew */
extern void func_020332a4(WifiSession *session, const u16 *name);
extern u64 func_02033308(WifiSession *session);                 /* the player's friend code */
extern int func_02033318(WifiSession *session, int useDefault); /* starts to connect */
extern int func_02033344(WifiSession *session);                 /* is that finished? */
extern int func_02033354(WifiSession *session);                 /* below 0: an error */
extern int func_02033390(WifiSession *session);                 /* logs in */
extern int func_02033488(WifiSession *session);                 /* logs out */
extern int func_020334c0(WifiSession *session);                 /* ends the connection */
extern int func_0203353c(WifiSession *session);                 /* .error */
extern int func_02033544(WifiSession *session);                 /* .errorCode */
extern int func_0203354c(WifiSession *session);                 /* .errorType */
extern void func_02033554(WifiSession *session);                /* clears the error */
extern int func_02033654(WifiSession *session);                 /* how many friends there are */
extern int func_020336a4(WifiSession *session);                 /* must the user data be saved? */
extern void func_020336b8(WifiSession *session);                /* they are saved */
extern int func_02033718(WifiSession *session, int players, const char *filter);    /* searches */
extern int func_02033770(WifiSession *session, int players);    /* lets friends come */
extern int func_020337b8(WifiSession *session, int friend);     /* connects to one */
extern int func_020337fc(WifiSession *session);                 /* cancels it */
extern int func_02033808(WifiSession *session, int isClosed);   /* nobody else may come */
extern void func_02033828(WifiSession *session, int id, int value);      /* an option */
extern void func_02033864(WifiSession *session);                /* ends the match */
extern int func_020338b8(WifiSession *session);                 /* ready for the next match */
extern int func_02032f38(WifiSession *session, int index, const FriendKey *key);    /* gives it */
extern void func_02033c2c(FriendWatch *watch, int perFrame, int interval, int isOnce,
                          FriendStatus *status, FriendDetails *details);
extern void func_02033c74(FriendWatch *watch, FriendKey *friends, int count, int unused);
extern void func_02033d28(FriendWatch *watch);                  /* ends it */
extern void func_02033d3c(SearchKey *key, const char *name, int value);
extern void func_02033d78(SearchKey *keys, int count);          /* tells the library */
extern int func_02034114(int type, int code);                   /* the text for an error */
extern int func_02034160(u32 text);                             /* is it the end? */
extern int func_02045678(void);                                 /* 4: connected */
enum { INTERNET_CONNECTED = 4 };
extern int func_02046ac4(void);                 /* this player's number in the match */
extern int func_02046ae0(void);                 /* how many players there are */
extern int func_02049684(FriendIntroduction *text, int size);   /* tells the friends */
extern int func_02051ab0(int candidate, const char *key, int fallback);     /* its value */
extern void func_02093bfc(void);                /* stops the console */

/* Main's own task for the link, func_0203467c starts it. */
extern u64 func_0203467c(void);
extern int func_020342f0(void);                 /* is a friend waiting? */
extern u8 *func_02034344(void);                 /* which friends are the same as another one */
extern void func_02034360(void);                /* forgets that */

/* Sets the next state. */
static inline void SetState(WifiTask *task, int state) {
    task->state = state;
    task->isNew = 1;
    task->frame = 0;
}

/* Is this the first frame of the state? */
static inline int TakeIsNew(WifiTask *task) {
    if (task->isNew != 0) {
        task->isNew = 0;
        return 1;
    }
    return 0;
}

extern void Ov004_SetWifiTask(WifiTask *task);
extern WifiTask *Ov004_GetWifiTask(void);
extern int Ov004_InitWifiTask(WifiTask *task);
extern void Ov004_RunWifiTask(WifiTask *task);
extern void Ov004_EndWifiTask(void);
extern void Ov004_WaitThenGoTo(WifiTask *task, int state, int frames);
extern char *Ov004_GetWifiText(int unused, int index);
extern void Ov004_FormatError(char *text, int size, int code, int unused, int index,
                              char *fallback);
extern void Ov004_ShowError(WifiTask *task, int code, int unused, int index, char *fallback);
extern void Ov004_ShowFriendError(WifiTask *task);
extern int Ov004_LoadUserInfo(WifiTask *task);
extern int Ov004_SaveWifiData(WifiTask *task, int parts);
enum { SAVE_USER_INFO = 1, SAVE_FRIENDS = 2 };
extern void Ov004_OnLogin(void);
extern int Ov004_RateOpponent(int candidate);
extern int Ov004_CheckMatching(WifiTask *task);
extern void Ov004_GoOnAfterLogin(WifiTask *task);
extern void Ov004_SplitFriendCode(u32 *parts, u64 code);
extern int Ov004_ShiftJisToUnicode(const char *src, u16 *dst);
extern int Ov004_Cp1252ToUnicode(const char *src, u16 *dst);
extern int Ov004_GetFriendEntry(int index, ListRow *row);

#endif /* OV004_WIFI_TASK_H_ */
