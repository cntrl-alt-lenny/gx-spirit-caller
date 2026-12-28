/* game/wifi_session.h: the game's own layer over the online library and the local wireless.
 *
 * WifiSession is the one object behind the Wifi_ functions (Wifi_GetSession gives it): the memory of
 * the library, this player's data, the last error, the state of matching and the callbacks of the
 * game. While a link over Wi-Fi is up, LinkTask runs each frame. Data to send waits in a
 * LinkSendList and travels in pieces, each behind a LinkPacket header. FriendWatch looks up which
 * friends are online, a few at a time.
 *
 * Names come from what this game's code does with them; "(guess)" marks what is likely but not
 * shown. */
#ifndef GAME_WIFI_SESSION_H_
#define GAME_WIFI_SESSION_H_

#include "game/dwc_session.h"

/* ---- The session ---- */

/* This player. */
typedef struct {
    unsigned int friendCodeLow;             /* the friend code, made at login */
    unsigned int friendCodeHigh;
    int profileId;                          /* 0x08: from the login */
    unsigned short playerName[DWC_PLAYER_NAME_SIZE];    /* 0x0c */
    DwcUserData userData;                   /* 0x40 */
    DwcRecord *friends;                     /* 0x80: WifiSession.friendCount records */
} WifiPlayer;                               /* 0x84 bytes */

/* The last message given to Wifi_SetKeepAlive. It is sent again after a quarter of
 * WifiSession.timeout in a match, so that the others do not time out. */
typedef struct {
    unsigned long long lastTick;            /* from OS_GetTick */
    int size;                               /* 0x08 */
    void *data;                             /* 0x0c */
} WifiKeepAlive;                            /* 0x10 bytes */

/* The callbacks as they are called. */
typedef void (*WifiErrorCallback)(int error, int errorCode, int errorType);
typedef void (*WifiBuddyCallback)(int friendIndex);
typedef void (*WifiClosedCallback)(int error, int isLocal, int isHost, int playerId,
                                   int friendIndex);
typedef void (*WifiFriendRemovedCallback)(int removedIndex, int sameAsIndex);
typedef int (*WifiRatingCallback)(int candidate);
typedef void (*WifiFriendStatusCallback)(int friendIndex, int status, char *location);
typedef void (*WifiLoginCallback)(int profileId);
typedef void (*WifiMatchCallback)(int isCancelled);
typedef void (*WifiFriendMatchCallback)(int isCancelled, int isSelf, int isHost, int friendIndex);
typedef void (*WifiNewPlayerCallback)(int friendIndex);
typedef void (*WifiFriendUpdateCallback)(int isChanged);
typedef void (*WifiPingCallback)(int latency, int playerId);
typedef void (*WifiReceiveCallback)(int playerId, unsigned char *data, unsigned int size);
typedef void (*WifiTimeoutCallback)(int playerId);
typedef void (*WifiSendCallback)(int size, int playerId);

typedef struct WifiSession {
    int gameCode;                           /* four letters */
    DwcSession dwc;                         /* 0x004: the library's memory */
    DwcLink link;                           /* 0xdf0: the connection to the internet */
    WifiPlayer player;                      /* 0xdfc */
    int error;                              /* 0xe80: the first from Dwc_GetErrorDetails, or 0 */
    int errorCode;                          /* 0xe84 */
    int errorType;                          /* 0xe88: 0 to 7 */
    int productId;                          /* 0xe8c */
    const char *gameName;                   /* 0xe90 */
    const char *secretKey;                  /* 0xe94 */
    int sendBufferSize;                     /* 0xe98: of a connection; 0: the library's default */
    int receiveBufferSize;                  /* 0xe9c */
    unsigned int maxPlayers;                /* 0xea0: counting this console */
    int playerBufferSize;                   /* 0xea4: to receive from one other player */
    char *playerBuffers;                    /* 0xea8: maxPlayers - 1 of them */
    int friendCount;                        /* 0xeac: records in player.friends */
    unsigned int timeout;                   /* 0xeb0: of a player's messages, in ms */
    unsigned int flags;                     /* 0xeb4: SESSION_... */
    int nameState;                          /* 0xeb8: from the login server; 2: name refused */
    void *(*alloc)(int size, int align);    /* 0xebc */
    void (*free)(void *block);              /* 0xec0 */
    WifiErrorCallback errorCallback;        /* 0xec4 */
    WifiBuddyCallback buddyCallback;        /* 0xec8: a friend has accepted too */
    WifiClosedCallback closedCallback;      /* 0xecc: a connection was closed */
    WifiFriendRemovedCallback friendRemovedCallback;    /* 0xed0 */
    int (*unkEd4)(void);                    /* 0xed4: overlay 4 sets one; no caller known */
    WifiRatingCallback ratingCallback;      /* 0xed8: how well a candidate fits */
    WifiFriendStatusCallback friendStatusCallback;      /* 0xedc */
    int (*unkEe0)(int, int, int, int);      /* 0xee0 */
    WifiLoginCallback loginCallback;        /* 0xee4 */
    WifiMatchCallback matchCallback;        /* 0xee8: a search for strangers has ended */
    WifiFriendMatchCallback friendMatchCallback;        /* 0xeec: hosting or joining */
    WifiNewPlayerCallback newPlayerCallback;            /* 0xef0 */
    void (*unkEf4)(int, int);               /* 0xef4 */
    int unkEf8;
    void (*matchClosedCallback)(void);      /* 0xefc: the host takes no new players now */
    WifiFriendUpdateCallback friendUpdateCallback;      /* 0xf00 */
    WifiPingCallback pingCallback;          /* 0xf04 */
    WifiReceiveCallback receiveCallback;    /* 0xf08 */
    WifiTimeoutCallback timeoutCallback;    /* 0xf0c */
    WifiSendCallback sendCallback;          /* 0xf10 */
    WifiKeepAlive keepAlive;                /* 0xf14 */
    int latency[DWC_MAX_PLAYERS];           /* 0xf24: by player number, from the ping */
} WifiSession;                              /* 0xfa4 bytes */

/* WifiSession.flags */
#define SESSION_UPDATE_ENABLED 0x1          /* set by Wifi_StartLogin, whatever its result */
#define SESSION_FRIENDS_CHANGED 0x100       /* they have to be saved */
#define SESSION_UPDATES_FRIENDS 0x200
#define SESSION_MATCH_ENDED 0x1000          /* matching has brought a result */
#define SESSION_MATCH_FOUND 0x2000          /* in a match with other players */
#define SESSION_SELF_CANCELLED 0x4000       /* isSelf of the friend match's cancellation */
#define SESSION_LEAVING_MATCH 0x10000       /* Wifi_EndMatch is closing the connections */
#define SESSION_MATCH_OVER 0x20000          /* set when the last other player has gone */
#define SESSION_CLOSE_MATCH 0x40000         /* the host is to take no new players */

extern WifiSession *Wifi_GetSession(void);
extern int Wifi_InitSession(WifiSession *session, int friendCount,
                            void *(*alloc)(int size, int align), void (*free)(void *block));
extern void *Wifi_AllocateClearedBlock(WifiSession *session, int size, int align);
extern void Wifi_FreeBlock(WifiSession *session, void *block);
extern void Wifi_FreeSessionBuffer(WifiSession *session);
extern int Wifi_SetGameCode(WifiSession *session, int gameCode);
extern void Wifi_SetServiceParameters(WifiSession *session, int productId, const char *gameName,
                                      const char *secretKey);
extern void Wifi_SetSocketBufferSizes(WifiSession *session, int sendBufferSize, int receiveBufferSize);
extern int Wifi_AllocReceiveBuffers(WifiSession *session, int maxPlayers, int playerBufferSize);

/* Login and errors */
extern int Wifi_StartLogin(WifiSession *session);
extern void Wifi_HandleLoginResult(int error, int profileId, int arg);  /* login done */
extern int Wifi_CaptureError(WifiSession *session);         /* returns .error */
extern int Wifi_GetError(WifiSession *session);
extern int Wifi_GetErrorCode(WifiSession *session);
extern int Wifi_GetErrorType(WifiSession *session);
extern void Wifi_UpdateSession(WifiSession *session);       /* with SESSION_UPDATE_ENABLED */

/* The user data and the friends */
extern int Wifi_CheckConsole(WifiSession *session);
extern int Wifi_CheckOrResetUserProfile(WifiSession *session);
extern void Wifi_ResetUserRecord(WifiSession *session);
extern int Wifi_IsUserRecordDirty(WifiSession *session);
extern void Wifi_MarkUserRecordSaved(WifiSession *session);
extern int Wifi_SetFriendKey(WifiSession *session, int index, const DwcRecord *key);
extern int Wifi_GetFriendKey(WifiSession *session, int index, DwcRecord *key);
extern int Wifi_ClearFriendList(WifiSession *session);
extern void Wifi_ClearBuddyFlags(WifiSession *session);
extern int Wifi_StartFriendSync(WifiSession *session);             /* brings the friends up to date */

/* Matching and the match */
extern void Wifi_SetSearchOption(WifiSession *session, int minPlayers, int timeout);
extern int Wifi_EndMatch(WifiSession *session);
extern int Wifi_GetPlayerMask(WifiSession *session);             /* one bit per player in the match */
extern int Wifi_IsMatchConnected(WifiSession *session);             /* in a match with other players? */
extern int Wifi_TrySendReliable(WifiSession *session, unsigned int mask, void *data, int size);
extern void Wifi_SendToPlayers(WifiSession *session, unsigned int mask, void *data, int size);
extern void Wifi_SetKeepAlive(WifiSession *session, int size, void *data);  /* sets .keepAlive */
extern void Wifi_UpdateKeepAlive(WifiSession *session);            /* sends it when it is time */

/* Callbacks of the game; each setter turns the interrupts off around the store. */
extern void Wifi_SetErrorCallback(WifiSession *session, WifiErrorCallback callback);
extern void Wifi_SetDisconnectCallback(WifiSession *session, WifiClosedCallback callback);
extern void func_02032fac(WifiSession *session, void (*callback)(int, int));
extern void func_02032fc8(WifiSession *session, int (*callback)(void));
extern void Wifi_SetRatingCallback(WifiSession *session, int (*callback)(int candidate));
extern void Wifi_SetFriendStatusCallback(WifiSession *session, WifiFriendStatusCallback callback);
extern void Wifi_SetLoginCallback(WifiSession *session, WifiLoginCallback callback);
extern void Wifi_SetReceiveCallback(WifiSession *session,
                          void (*callback)(int, unsigned char *, unsigned int));

/* ---- Sending over the link ---- */

/* Head of one piece of a message; `size` bytes of data follow, padded to 4. */
typedef struct {
    unsigned short id;                      /* channel, and the sender from bit 11 on */
    unsigned short pos;                     /* of this piece in the message */
    unsigned short size;                    /* 0x04 */
    unsigned char flags;                    /* 0x06: LINK_PACKET_... */
    unsigned char unk7;
} LinkPacket;                               /* 8 bytes */

#define LINK_CHANNEL_MASK 0x7ff
#define LINK_SENDER_SHIFT 11
#define LINK_PACKET_FIRST 1
#define LINK_PACKET_LAST 2

/* Why the list calls LinkMessage.done. */
enum { LINK_MESSAGE_SENT = 1, LINK_MESSAGE_DISCARDED = 2 };

typedef struct LinkMessage LinkMessage;
struct LinkMessage {
    LinkMessage *newer;
    LinkMessage *older;                     /* 0x04 */
    int id;
    unsigned short channel;                 /* 0x0c */
    unsigned short sender;
    int flags;                              /* 0x10: LINK_MESSAGE_... below */
    unsigned int sent;                      /* 0x14: bytes packed so far */
    unsigned int size;                      /* 0x18 */
    void *data;                             /* 0x1c */
    void (*done)(int result, int id, unsigned short channel, unsigned short sender);    /* 0x20 */
};                                          /* 0x24 bytes */

#define LINK_MESSAGE_KEEP_DATA 1            /* the data is not freed with the message */
#define LINK_MESSAGE_DISCARDABLE 2          /* may make room while nothing of it is sent */

/* The messages still to send: added at `newest`, sent from `oldest`. */
typedef struct LinkSendList {
    int nextId;                             /* never -1 */
    int unk04;
    LinkMessage *newest;                    /* 0x08 */
    LinkMessage *oldest;                    /* 0x0c */
    void *(*alloc)(int size, int align);    /* 0x10 */
    void (*free)(void *block);
} LinkSendList;                             /* 0x18 bytes */

extern LinkSendList *SendQueue_GetCurrent(void);
/* Makes the list the current one; without a list it allocates one. */
extern void SendQueue_Create(LinkSendList *list, void *(*alloc)(int size, int align),
                             void (*free)(void *block));
extern void SendQueue_SetAllocator(LinkSendList *list, void *(*alloc)(int size, int align),
                          void (*free)(void *block));
extern void SendQueue_FreeBlock(LinkSendList *list, void *block);                 /* list->free */
extern void *SendQueue_AllocCleared(LinkSendList *list, int size);                   /* cleared block */
extern int Link_QueueSend(LinkSendList *list, unsigned short channel, int sender, int flags,
                         int size, void *data,
                         void (*done)(int, int, unsigned short, unsigned short));
/* Packs what fits of the waiting messages into `dst`; returns the bytes used. */
extern unsigned int Wifi_PackSendQueue(LinkSendList *list, unsigned char *dst, unsigned int capacity);

/* ---- The link over Wi-Fi ---- */

#define LINK_BUFFER_SIZE 0x400

/* The task of the link (Wifi_GetLinkTask gives it). */
typedef struct LinkTask {
    char node[0x10];                        /* for Task_ScheduleNode and Task_EndNode */
    unsigned long long nodeId;              /* 0x10 */
    char pad18[0x18];
    int isStopRequested;                    /* 0x30 */
    int unk34;                              /* 1: the last step ran in a match */
    int sendSize;                           /* 0x38: bytes in sendBuffer */
    int pendingMask;                        /* 0x3c: players that have not been sent it */
    unsigned char sendBuffer[LINK_BUFFER_SIZE];     /* 0x40 */
    unsigned int friendOnline[2];           /* 0x440: one bit per friend */
    unsigned char sameFriend[0x3c];         /* 0x448: of a duplicate, the other's index + 1 */
    LinkPacket keepAlive;                   /* 0x484: an empty piece on channel 0 */
} LinkTask;                                 /* 0x48c bytes */

extern unsigned long long Wifi_StartLinkTask(void);     /* the node's id, or 0 */
extern void Wifi_RequestLinkTaskStop(void);
extern int Wifi_SetUpGameSession(LinkTask *task);
extern void Wifi_SendQueuedMessages(LinkTask *task, int capacity);    /* packs and sends */
/* The received message's length once its last piece has been copied, else 0. */
extern int Wifi_Receive(int channel, char *out);

/* ---- The local wireless ---- */

typedef struct LinkWireless {
    char pad00[0x28];
    unsigned short localPlayerId;           /* 0x28: for Link_GetLocalPlayerId */
} LinkWireless;

extern unsigned short Link_ReadStoredPlayerId(LinkWireless *wireless);

/* ---- Which friends are online ---- */

/* FriendWatch.mode: how the friend's own text comes back. */
enum { FRIEND_WATCH_OFF, FRIEND_WATCH_TEXT, FRIEND_WATCH_DATA };

typedef struct {
    signed char friendIndex;                /* in the friend records */
    unsigned char state;                    /* DWC_PRESENCE_... */
    unsigned char maxPlayers;               /* of a friend who hosts, else 0 */
    unsigned char playerCount;
} FriendStatus;                             /* 4 bytes */

typedef struct {
    char data[0x100];                       /* the friend's own text, or the data coded in it */
    int size;                               /* 0x100: of the data; -1: none */
} FriendDetails;                            /* 0x104 bytes */

typedef struct FriendWatch {
    unsigned char mode;                     /* FRIEND_WATCH_... */
    signed char next;                       /* friend to look at next */
    signed char perFrame;
    signed char count;                      /* 0x03: entries used in status */
    int wait;                               /* 0x04: frames until the next round */
    int interval;                           /* 0x08: wait after each round */
    FriendStatus *status;                   /* 0x0c */
    FriendDetails *details;                 /* 0x10: beside status, or null */
} FriendWatch;                              /* 0x14 bytes */

extern void Wifi_UpdateFriendWatch(FriendWatch *watch, DwcRecord *friends, int friendCount,
                                   int stateMask);
extern int Wifi_FindEntryIndexByByteKey(FriendWatch *watch, int friendIndex);  /* its status entry, or -1 */
extern int Wifi_ReadFriendStatus(FriendWatch *watch, FriendStatus *status, FriendDetails *details,
                         DwcRecord *friendRecord, int stateMask);
extern void Wifi_RefreshFriendStatus(FriendWatch *watch, DwcRecord *friends, int friendCount,
                          int friendIndex, int stateMask);

#endif /* GAME_WIFI_SESSION_H_ */
