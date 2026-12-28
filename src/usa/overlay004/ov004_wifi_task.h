/* ov004_wifi_task.h: the task that goes through a visit to Nintendo Wi-Fi Connection.
 *
 * It runs alongside Ov004_UpdateWifiScene. Each state indexes gOv004_WifiStates. */
#ifndef OV004_WIFI_TASK_H_
#define OV004_WIFI_TASK_H_

#include "../game/ov004_core.h"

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

/* The friends that are connected. Wifi_UpdateFriendWatch asks for a few in each frame. */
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
    char node[0x30];                /* for Task_ScheduleNode and Task_EndNode */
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

/* region_sync: this region's own header
 * The fields from friends to nameState are eight bytes earlier here than in EUR. */
/* Nothing but the parts that this overlay uses. Wifi_GetSession gives the object. */
#define SESSION_UPDATE_ENABLED 1            /* Wifi_StartLogin has been called */
#define SESSION_FRIENDS_CHANGED 0x100       /* they have to be saved */
#define SESSION_UPDATES_FRIENDS 0x200
#define SESSION_MATCH_ENDED 0x1000
#define SESSION_MATCH_FOUND 0x2000
typedef struct {
    char unk000[0xe74];
    FriendKey *friends;
    int error;                      /* 0xe78 */
    int errorCode;
    int errorType;                  /* 0xe80 */
    char unke84[0x20];
    int friendCount;                /* 0xea4 */
    int unkea8;
    u32 flags;                      /* 0xeac: SESSION_... */
    int nameState;                  /* 0xeb0: 2: the name was refused */
} WifiSession;
/* WifiSession.error */
enum { ERROR_FRIEND_10 = 10, ERROR_FRIEND_11, ERROR_FRIEND_12, ERROR_FRIEND_FULL };

/* Tasks */
/* Only the size is forwarded to the allocator. */
extern void *Task_AllocMemory(int size, int unused1, int unused2);
extern u64 Task_ScheduleNode(void *node, u64 flags, void (*on_run)(WifiTask *),
        int (*check)(void *));
extern void Task_EndNode(void *task);                          /* ends it */
extern void Task_ClearMemory(void *memory, int size);              /* clears it */
extern void Wifi_RequestLinkTaskStop(void);             /* ends main's own task for the link */

/* Main's part of the Wi-Fi library, the session */
extern WifiSession *Wifi_GetSession(void);
extern int Wifi_SetUserRecord(WifiSession *session, WifiUserRecord *userData);          /* takes it */
extern int Wifi_GetUserRecord(WifiSession *session, WifiUserRecord *userData);          /* gives it */
extern int Wifi_SetFriendKey(WifiSession *session, int index, const FriendKey *key);      /* takes it */
extern void func_02032f74(WifiSession *session, int (*callback)(void));
extern void Wifi_SetRatingCallback(WifiSession *session, int (*rate)(int candidate));
extern void Wifi_SetLoginCallback(WifiSession *session, void (*onLogin)(int profileId));
extern int Wifi_EnsureUserRecord(WifiUserRecord *userData, int gameCode);  /* 1 if newly made */
extern int Wifi_CheckConsole(WifiSession *session);                 /* record for this console? */
extern int Wifi_CheckOrResetUserProfile(WifiSession *session);                 /* was it ever connected? */
extern void Wifi_ResetUserRecord(WifiSession *session);                /* makes the user data anew */
extern void Wifi_SetPlayerName(WifiSession *session, const u16 *name);
extern u64 Wifi_GetFriendCode(WifiSession *session);                 /* the player's friend code */
extern int Wifi_StartConnection(WifiSession *session, int useDefault); /* starts to connect */
extern int Wifi_PollConnection(WifiSession *session);                 /* is that finished? */
extern int Wifi_CaptureConnectionError(WifiSession *session);                 /* below 0: an error */
extern int Wifi_StartLogin(WifiSession *session);                 /* logs in */
extern int Wifi_LogOut(WifiSession *session);                 /* logs out */
extern int Wifi_StepDisconnect(WifiSession *session);                 /* ends the connection */
extern int Wifi_GetError(WifiSession *session);                 /* .error */
extern int Wifi_GetErrorCode(WifiSession *session);                 /* .errorCode */
extern int Wifi_GetErrorType(WifiSession *session);                 /* .errorType */
extern void Wifi_CleanUpAndClearError(WifiSession *session);                /* clears the error */
extern int Wifi_CountFriends(WifiSession *session);                 /* how many friends there are */
extern int Wifi_IsUserRecordDirty(WifiSession *session);                 /* must the user data be saved? */
extern void Wifi_MarkUserRecordSaved(WifiSession *session);                /* they are saved */
extern int Wifi_SearchForOpponent(WifiSession *session, int players, const char *filter);    /* searches */
extern int Wifi_WaitForFriend(WifiSession *session, int players);    /* lets friends come */
extern int Wifi_JoinFriend(WifiSession *session, int friend);     /* connects to one */
extern int Wifi_CancelMatch(WifiSession *session);                 /* cancels it */
extern int Wifi_CloseMatchToNewPlayers(WifiSession *session, int isClosed);   /* nobody else may come */
extern void Wifi_SetSearchOption(WifiSession *session, int minPlayers, int timeout);
extern int Wifi_EndMatch(WifiSession *session);                 /* ends the match */
extern int Wifi_ResetMatch(WifiSession *session);                 /* ready for the next match */
extern int Wifi_GetFriendKey(WifiSession *session, int index, FriendKey *key);       /* gives it */
extern void Wifi_StartFriendWatch(FriendWatch *watch, int perFrame, int interval, int isOnce,
                          FriendStatus *status, FriendDetails *details);
extern void Wifi_UpdateFriendWatch(FriendWatch *watch, FriendKey *friends, int count, int unused);
extern void Wifi_StopFriendWatch(FriendWatch *watch);                  /* ends it */
extern void Wifi_InitSearchKey(SearchKey *key, const char *name, int value);
extern void Wifi_RegisterSearchKeys(SearchKey *keys, int count);          /* tells the library */
extern int Wifi_FindErrorText(int type, int code);                   /* the text for an error */
extern int Wifi_ShouldLogOutForError(u32 text);                             /* is it the end? */
extern int Dwc_UpdateConnectionStatus(void);                                 /* 4: connected */
enum { INTERNET_CONNECTED = 4 };
extern int Dwc_GetLocalPlayerId(void);                 /* this player's number in the match */
extern int Dwc_GetPlayerCount(void);                 /* how many players there are */
extern int DwcFriends_SetEncodedLocation(FriendIntroduction *text, int size);   /* tells the friends */
extern int DwcMatch_GetServerInt(int candidate, const char *key, int fallback);     /* its value */
extern void OS_HaltForever(void);                /* stops the console */

/* Main's own task for the link, Wifi_StartLinkTask starts it. */
extern u64 Wifi_StartLinkTask(void);
extern int Wifi_HasWaitingFriend(void);                 /* is a friend waiting? */
extern u8 *Wifi_GetDuplicateFriendMap(void);                 /* which friends are the same as another one */
extern void Wifi_ClearDuplicateFriendMap(void);                /* forgets that */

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
extern int Ov004_EndWifiTask(void *node);
extern void Ov004_WaitThenGoTo(WifiTask *task, int state, int frames);
extern char *Ov004_GetWifiText(int unused, int index);
extern void Ov004_FormatError(char *text, int size, int code, int unused, int index,
                              char *fallback);
extern void Ov004_ShowError(WifiTask *task, int code, int unused, int index, char *fallback);
extern void Ov004_ShowFriendError(WifiTask *task);
extern int Ov004_LoadUserInfo(WifiTask *task);
extern int Ov004_SaveWifiData(WifiTask *task, int parts);
enum { SAVE_USER_INFO = 1, SAVE_FRIENDS = 2 };
extern void Ov004_OnLogin(int profileId);
extern int Ov004_RateOpponent(int candidate);
extern int Ov004_CheckMatching(WifiTask *task);
extern void Ov004_GoOnAfterLogin(WifiTask *task);
extern void Ov004_SplitFriendCode(u32 *parts, u64 code);
extern int Ov004_ShiftJisToUnicode(const char *src, u16 *dst);
extern int Ov004_Cp1252ToUnicode(const char *src, u16 *dst);
extern int Ov004_GetFriendEntry(int index, ListRow *row);

#endif /* OV004_WIFI_TASK_H_ */
