/* game/dwc_session.h: the work memory of the game's online part (the Dwc and DWC functions).
 *
 * One DwcSession (gDwcControl) holds the work of its four parts one after another: login
 * (gDwcLogin), friends (gDwcFriends), match (gDwcMatchWork, from DwcMatch_GetWork) and the
 * transfer of data. Beside it stand the console's saved Wi-Fi settings and the state of the
 * connection to the internet.
 *
 * Names come from this game's code and strings; "(guess)" marks what is likely but not shown.
 * Plain C types, because our files define u32 in two ways.
 * region_sync: this region's own header (EUR's match record has 8 more bytes at 0x174). */
#ifndef GAME_DWC_SESSION_H_
#define GAME_DWC_SESSION_H_

#include "buddy_service.h"

struct DwcHttp;

/* ---- The Wi-Fi settings saved in the console ---- */

/* One of four pages. The first three are a connection each; in the last only the checksum is
 * known. Overlay 4 has the same page as StoredProfile. */
typedef struct {
    unsigned char pad00[0x40];
    unsigned char ssid[0x20];       /* 0x40 */
    unsigned char pad60[0x60];
    unsigned char address[4];       /* 0xc0: all zero: the network gives one */
    unsigned char gateway[4];       /* 0xc4 */
    unsigned char dns1[4];          /* 0xc8 */
    unsigned char dns2[4];          /* 0xcc */
    unsigned char subnetBits;       /* 0xd0: length of the subnet mask */
    unsigned char padd1[0x16];
    unsigned char status;           /* 0xe7: 0 to 2, or DWC_PAGE_EMPTY */
    unsigned char pade8[7];
    unsigned char active;           /* 0xef: one bit per connection in use, in the first two */
    unsigned char owner[14];        /* 0xf0: the console's user ID, packed; in the first two */
    unsigned short crc;             /* 0xfe: of all bytes before it */
} DwcSettingsPage;                  /* 0x100 bytes */
#define DWC_PAGE_EMPTY 0xff
#define DWC_PAGE_CRC_SIZE 0xfe
enum { DWC_CONNECTION_PAGES = 3, DWC_SETTINGS_PAGES = 4 };

/* DWC_BM_Init clears it as a whole: 0x700 bytes. */
typedef struct DwcSettingsWork {
    DwcSettingsPage pages[DWC_SETTINGS_PAGES];
    unsigned char check[0x100];     /* 0x400: a page read back for comparison */
    unsigned short crcTable[0x100]; /* 0x500 */
} DwcSettingsWork;

/* The console's user ID, unpacked by DWCi_BM_GetWiFiInfo. */
typedef struct DwcConsoleId {
    unsigned long long userId;      /* 0: the server does not know this console yet */
    unsigned long long newUserId;   /* 0x08: made here, becomes userId after the first login */
    unsigned short unk10;
    unsigned short unk12;
} DwcConsoleId;

/* ---- The connection to the internet (gDwcLink) ---- */

typedef struct DwcLink {
    int stepResult;                 /* from DwcAp_StepConnection; not 0: it has come to an end */
    unsigned short state;           /* 0x04: DWC_LINK_... */
    unsigned short isWatched;       /* 0x06: connected, and the wireless part is to stay so */
    unsigned short dmaNumber;       /* 0x08 */
    unsigned short mode;            /* 0x0a: always 1 */
} DwcLink;                          /* 0xc bytes */
enum {
    DWC_LINK_READY = 1,
    DWC_LINK_CONNECTING,
    DWC_LINK_CHECKING,              /* came to an end, the result is not looked at yet */
    DWC_LINK_CONNECTED,
    DWC_LINK_DISCONNECTING,
    DWC_LINK_LOST,
    DWC_LINK_FAILED,
    DWC_LINK_BROKEN                 /* failed with an error that also blocks disconnecting */
};

/* What DwcAp_InitConnection wants. */
typedef struct {
    void *(*alloc)(int block, int size);
    void (*free)(int block, void *p, int size);
    unsigned char dmaNumber;
    unsigned char mode;
    unsigned char unk0a;
    unsigned char unk0b;
} DwcLinkSettings;                  /* 0xc bytes */

/* ---- The search for an access point (DwcAp_GetWorkBlock) ---- */

/* Block 1. */
typedef struct {
    void *(*alloc)(int block, int size);
    void (*free)(int block, void *p, int size);
    unsigned char allocated;        /* 0x08: one bit for each block */
    unsigned char unk09;            /* what DwcAp_GetState returns */
    unsigned char state;            /* 0x0a: DwcAp_GetState() when the error came (guess) */
    unsigned char unk0b;
    int error;                      /* 0x0c: from DwcAp_RecordError */
    int checkError;                 /* 0x10: (guess) set after the connection check */
    unsigned char unk14;
    unsigned char networkKind;      /* 0x15 */
    unsigned char unk16;
    unsigned char selectedKind;     /* 0x17: from DwcAp_StoreSelectedKind */
} DwcApContext;                     /* 0x18 bytes */

/* A network to try: 9 of them in DwcApWork. */
typedef struct {
    unsigned char unk0;             /* low 4 bits: 1 when the search by name has found it */
    unsigned char kind;             /* 0x01 */
    unsigned char unk2;
    unsigned char ssidLength;       /* 0x03 */
    unsigned char ssid[0x20];       /* 0x04 */
} DwcApCandidate;                   /* 0x24 bytes */

/* How a found network is getting on. */
typedef struct {
    unsigned char result;           /* 0: can be tried, also again; 1 to 4: failed */
    unsigned char unk1;
    unsigned char level;            /* 0x2: the highest one reported */
    unsigned char channel : 7;      /* 0x3: of the search that reported that level, from 0 */
    unsigned char isDone : 1;
} DwcApFoundState;

/* A network the wireless part reported. */
typedef struct {
    unsigned char unk00[4];
    unsigned char bssid[6];         /* 0x04: (guess) */
    unsigned short ssidLength;      /* 0x0a */
    unsigned char ssid[0x20];       /* 0x0c */
    unsigned char unk2c[0xa];
    unsigned short channel;         /* 0x36 */
    unsigned char unk38[0x88];
} DwcApFound;                       /* 0xc0 bytes */

/* Block 0x10. */
typedef struct DwcApWork {
    DwcSettingsPage pages[DWC_CONNECTION_PAGES];
    DwcApCandidate candidates[9];   /* 0x300 */
    DwcApFoundState foundState[11]; /* 0x444 */
    DwcApFound found[11];           /* 0x470 */
    unsigned long long tick;        /* 0xcb0: when the last search, or the wait for
                                     * an address, started */
    unsigned char unkcb8[0x52];
    unsigned char dmaNumber;        /* 0xd0a */
    unsigned char mode : 2;         /* 0xd0b */
    unsigned char unkd0b : 2;
    unsigned char retries : 4;
    unsigned char unkA : 4;         /* 0xd0c: DwcLinkSettings.unk0a */
    unsigned char unkB : 2;         /* DwcLinkSettings.unk0b */
    unsigned char unkd0c : 2;
    unsigned char networkKind;      /* 0xd0d: below 6: a saved connection is in use (guess) */
    unsigned char unkd0e;
    unsigned char candidate;        /* 0xd0f: the one being searched for, in candidates or,
                                     * in state 4, in found */
    unsigned char candidateCount;   /* 0xd10 */
    signed char channel;            /* 0xd11: of the search, from 0 */
    unsigned char foundCount;       /* 0xd12 */
    unsigned char joinIndex;        /* 0xd13: the found network being connected to (guess) */
    unsigned char unkd14[2];
    unsigned short channelMask;     /* 0xd16 */
} DwcApWork;                        /* 0xd18 bytes */

/* Block 4: what SOC_Startup is given. */
typedef struct {
    int unk00;
    void *(*alloc)(int block, int size);
    void (*free)(int block, void *p, int size);
    int isAutoAddress;              /* 0x0c: the network gives the addresses */
    int address;                    /* 0x10 */
    int subnetMask;
    int gateway;
    int dns1;
    int dns2;                       /* 0x20 */
    int unk24[9];                   /* 0x24: gDwcApSocketSettingsDefaults has 0x1000 in the first two */
    const char *unk48;              /* 0x48: "NINTENDO-DS" in gDwcApSocketSettingsDefaults */
    int unk4c;                      /* 0x4c: 4 in gDwcApSocketSettingsDefaults */
    int unk50[2];
} DwcApSocketSettings;              /* 0x58 bytes */

/* ---- Errors, for Dwc_SetError with a detail number ---- */
enum {
    DWC_ERROR_LOGIN = 2,            /* (guess) */
    DWC_ERROR_NETWORK = 6,          /* (guess) */
    DWC_ERROR_FATAL = 9,            /* no later error replaces it */
    DWC_ERROR_NOT_HOSTING = 11,     /* the friend to join is not waiting for players */
    DWC_ERROR_HOST_FULL = 13
};

/* ---- Records of players ---- */

/* A friend or a login ID: 12 bytes that hold one of three things. */
typedef struct DwcRecord {
    unsigned int flags;             /* bits 11 and 12: DWC_RECORD_...; below: top of the user ID */
    unsigned int low;               /* user ID, friend key (low half) or profile ID */
    unsigned int high;              /* player ID or friend key (high half) */
} DwcRecord;
/* From Dwc_GetFriendDataType. */
enum { DWC_RECORD_EMPTY, DWC_RECORD_LOGIN_ID, DWC_RECORD_FRIEND_KEY, DWC_RECORD_PROFILE_ID };

/* This player's own record, kept with the saved game. */
typedef struct DwcUserData {
    int size;                       /* 0x40 */
    DwcRecord tempLoginId;          /* 0x04: used until the server has accepted a login ID */
    DwcRecord loginId;              /* 0x10 */
    int profileId;                  /* 0x1c */
    unsigned int flags;             /* 0x20: bit 0: changed, is to be saved */
    unsigned int gameCode;          /* 0x24: four letters */
    int unk28[5];
    int crc;                        /* 0x3c */
} DwcUserData;                      /* 0x40 bytes */

/* A text made of a user ID (9 characters), the game code (4) and a player ID (7). */
enum { DWC_USER_NAME_SIZE = 21, DWC_USER_ID_LENGTH = 9 };
enum { DWC_PLAYER_NAME_SIZE = 26 };

/* ---- The presence server (the Gp functions) ---- */

/* What a player tells the friends; from the calls of DwcFriends_SetPresence. */
enum {
    DWC_PRESENCE_OFFLINE,
    DWC_PRESENCE_ONLINE,
    DWC_PRESENCE_PLAYING,
    DWC_PRESENCE_SEARCHING,         /* for anybody */
    DWC_PRESENCE_SEARCHING_FRIENDS,
    DWC_PRESENCE_JOINING,
    DWC_PRESENCE_HOSTING
};

typedef struct GpBuddyStatus {
    int profileId;
    int status;                     /* 0x004: DWC_PRESENCE_... */
    char statusText[0x100];         /* 0x008: a host's "/SCM/4/SCN/2/VER/3" */
    char location[0x100];           /* 0x108: the game's own text */
    unsigned int address;
    int port;
} GpBuddyStatus;                    /* 0x210 bytes */

/* The answers to a login, to Gp_RequestProfile and to a search are in buddy_service.h. The last name
 * of a profile is the user name of the player here. */

/* What the four events bring. */
enum { GP_EVENT_ERROR, GP_EVENT_BUDDY_REQUEST, GP_EVENT_STATUS, GP_EVENT_MESSAGE };
typedef struct GpError {
    int result;
    int code;
} GpError;
typedef struct {
    int profileId;
    int date;
    char *text;
} GpMessage;

/* ---- Login (gDwcLogin) ---- */

typedef void (*DwcAuthCallback)(char *authToken, char *challenge, int arg);
typedef void (*DwcLoginCallback)(int error, int profileId, int arg);

typedef struct {
    unsigned short playerName[DWC_PLAYER_NAME_SIZE];
    char userName[12];              /* 0x34: from the game code on */
    void *(*alloc)(int block, int size);
    void (*free)(int block, void *p, int size);
} DwcAuthConfig;                    /* 0x48 bytes */

/* The answer of the authentication server; the texts are named after its fields. */
typedef struct {
    int code;                       /* below 0: error */
    char returnCode[4];
    char dateTime[0xf];             /* 0x008 */
    char locator[0x33];             /* 0x017 */
    char token[0x12d];              /* 0x04a */
    char challenge[9];              /* 0x177 */
    char cookie[0x41];              /* 0x180 */
    unsigned char pad1c1[3];
} DwcAuthResult;                    /* 0x1c4 bytes */
enum { DWC_AUTH_RUNNING = 0, DWC_AUTH_DONE = 0x15 };    /* from DwcAuth_GetStatus */

typedef struct DwcLoginWork {
    GpConnection **gp;
    int state;                      /* 0x004: DWC_LOGIN_... */
    int productId;                  /* 0x008 */
    unsigned int gameCode;          /* 0x00c */
    unsigned short *playerName;     /* 0x010 */
    DwcLoginCallback callback;      /* 0x014 */
    int callbackArg;
    DwcUserData *userData;          /* 0x01c */
    int unk20;
    struct DwcHttp *authWork;       /* 0x024: 0x1c10 bytes while the authentication runs */
    unsigned long long authTick;    /* 0x028: when that started */
    int isConnecting;               /* 0x030: waits for the presence server, 60 seconds at most */
    unsigned long long connectTick; /* 0x034: when that started */
    DwcRecord tempLoginId;          /* 0x03c */
    char authToken[0x100];          /* 0x048 */
    char challenge[0x100];          /* 0x148 */
    char userName[DWC_USER_NAME_SIZE];  /* 0x248 */
} DwcLoginWork;                     /* 0x260 bytes */
enum {
    DWC_LOGIN_IDLE,
    DWC_LOGIN_AUTHENTICATING,
    DWC_LOGIN_CONNECTING,           /* with a login ID the server knows */
    DWC_LOGIN_FIRST_CONNECTING,     /* with a new one: is its profile still free? */
    DWC_LOGIN_NAMING_PROFILE,       /* writes the user name to it, until it can be read back */
    DWC_LOGIN_DONE
};

/* ---- Friends (gDwcFriends) ---- */

typedef void (*DwcUpdateCallback)(int error, int isChanged, int arg);
typedef void (*DwcStatusCallback)(int friendIndex, int status, char *location, int arg);
typedef void (*DwcRemovedCallback)(int removedIndex, int sameAsIndex, int arg);

typedef struct {
    int state;                      /* DWC_FRIENDS_... */
    GpConnection **gp;
    unsigned int pollCount;         /* 0x08: calls of Gp_UpdateConnection since the login */
    unsigned long long pollTick;    /* 0x0c: the last of them */
    int friendCount;                /* 0x14 */
    DwcRecord *friends;             /* 0x18 */
    unsigned char checkedCount;     /* 0x1c: the update has gone through so many records */
    unsigned char isChanged;        /* 0x1d: the records are to be saved; can be set without a
                                     * change in them */
    unsigned char phase;            /* 0x1e: DWC_UPDATE_... */
    unsigned char doneParts;        /* 0x1f: 2: the update is finished */
    int unk20;
    int unk24;
    unsigned short *playerName;     /* 0x28 */
    DwcUpdateCallback updateCallback;   /* 0x2c */
    int updateArg;
    DwcStatusCallback statusCallback;   /* 0x34 */
    int statusArg;
    DwcRemovedCallback removedCallback; /* 0x3c */
    int removedArg;
    void (*buddyCallback)(int friendIndex, int arg);    /* 0x44: a friend has accepted too */
    int buddyArg;
    int unk4c;
    int unk50;
    /* The game sets these to two of its functions; no call of them is known. */
    void (*unk54)(int, int, void *, int);
    void (*unk58)(int, int, int, int, void *);
} DwcFriendsWork;                   /* 0x5c bytes */
enum { DWC_FRIENDS_IDLE, DWC_FRIENDS_UPDATING, DWC_FRIENDS_UPDATED };

/* The DWC_PRESENCE_ status of a friend, 0 if not known. friendRecord is needed; each of the
 * pointers that take a result may be 0. */
unsigned char DwcFriends_GetFriendStatus(DwcRecord *friendRecord, char *maxPlayers,
    char *playerCount, char *location);
int DwcFriends_GetStatusWithData(DwcRecord *friendRecord, char *maxPlayers, char *playerCount,
    char *data, int *size);
int DwcFriends_GetFriendStatusAndLocation(DwcRecord *friendRecord, char *location);
enum {
    DWC_UPDATE_START,               /* compares the server's list with the saved records */
    DWC_UPDATE_ADD_BUDDIES,         /* asks for each record that is missing there */
    DWC_UPDATE_SEARCHING,           /* waits for the search for a login ID */
    DWC_UPDATE_DONE
};

/* ---- Match (gDwcMatchWork) ---- */

/* One of 32 (gDwcConnectionInfos); Gt2_GetConnectionData returns it for a connection. */
typedef struct {
    unsigned char slot;             /* index in gDwcConnectionSlots, the table of the connections */
    unsigned char playerId;
    unsigned short unk2;
    int unk4;
} DwcPeerData;

/* A try to get through the routers to another player. The tag is that of the same record in
 * dwc_match.h, which cannot be included beside this header. */
typedef struct DwcMatchNat {
    unsigned char side;             /* 1: this console connects, 0: it waits for the other one */
    unsigned char retries;
    unsigned short port;
    unsigned int address;
    int cookie;                     /* 0x8: the number both sides give the server; 0: none */
} DwcNatPeer;

/* Where to reach a peer, as DwcMatch_HandleNatResult gets it. */
typedef struct {
    unsigned char unk0;
    unsigned char unk1;
    unsigned short port;            /* in network order */
    unsigned int address;
} DwcNatAddress;                    /* 8 bytes */

enum { DWC_MAX_PLAYERS = 32 };

struct GsBrowser;                   /* game/server_browser.h */
struct GsReport;                    /* game/datagrams.h */

typedef struct {
    GpConnection **gp;
    void **socket;                  /* 0x004 */
    void *socketCallbacks;          /* 0x008 */
    unsigned char connectRetries;   /* 0x00c: 5 at most */
    unsigned char peerCount;        /* 0x00d: connected players without this one */
    unsigned char maskedPeerCount;  /* 0x00e: the same, but only those in playerMask */
    unsigned char unk0f;
    struct GsReport *report;        /* 0x010: tells the server list about this console */
    unsigned char numPlayers;       /* 0x014: "numplayers", without this one */
    volatile unsigned char type;    /* 0x015: "dwc_mtype": DWC_MATCH_...; the original loads it
                                     * again for each test, so it is volatile */
    unsigned char maxPlayers;       /* 0x016: "maxplayers", without this one */
    unsigned char isReserved;       /* 0x017: a place is kept for reservedId */
    unsigned char isReportOver;     /* 0x018: Dwc_UpdateSession is to stop the report */
    unsigned char unk19;
    unsigned short publicPort;      /* 0x01a: of this console, as the server list sees it */
    unsigned int publicAddress;     /* 0x01c */
    int reservedId;                 /* 0x020: "dwc_mresv", a profile ID */
    unsigned int peerAddresses[DWC_MAX_PLAYERS];    /* 0x024: for commands */
    unsigned short peerPorts[DWC_MAX_PLAYERS];      /* 0x0a4 */
    struct GsBrowser *browser;      /* 0x0e4: the list of servers, from GsBrowser_CreateBrowser */
    int queryDelay;                 /* 0x0e8: 0: do not ask again, 1: in 1 s, 2: in 3 s. In
                                     * DWC_MATCH_STATE_SEARCH both mean 3 s, and 3 s more for
                                     * each connected player */
    unsigned long long queryTick;   /* 0x0ec */
    int peerIds[DWC_MAX_PLAYERS];   /* 0x0f4: profile IDs, the host first */
    unsigned char natRepeats;       /* 0x174: how often the same cookie came again */
    unsigned char natFailures;      /* 0x175: 5 at most */
    unsigned short natNumber;       /* 0x176: random, the upper half of the next cookie */
    unsigned int natCookie;         /* 0x178: the last one that came */
    unsigned long long natTick;     /* 0x17c: since when a new one is awaited; 0: is not */
    unsigned long long connectTick; /* 0x184: since when the other console should connect */
    DwcNatPeer nat;                 /* 0x18c */
    int state;                      /* 0x198: DWC_MATCH_STATE_... */
    unsigned char pad1a4[0x10];
    unsigned short wantedPort;      /* 0x1ac: the server looked up in DWC_MATCH_STATE_LOOK_UP */
    unsigned short unk1b6;
    unsigned int wantedAddress;     /* 0x1b0 */
    unsigned char pad1bc[0x44];
    int profileId;                  /* 0x1f8: "dwc_pid", of this player */
    int requestedId;                /* 0x1fc: profile ID of the player asked for a match, or looked
                                     * for in the server list */
    int unk208;
    int unk20c;
    unsigned int connectAddresses[DWC_MAX_PLAYERS]; /* 0x208: for the connections */
    unsigned short connectPorts[DWC_MAX_PLAYERS];   /* 0x288 */
    unsigned char playerIds[DWC_MAX_PLAYERS];       /* 0x2c8: each player's number in the match */
    unsigned int playerMask;        /* 0x2e8: one bit per player number */
    char *gameName;                 /* 0x2ec */
    char *secretKey;                /* 0x2f0 */
    DwcRecord *friends;             /* 0x2f4 */
    int friendCount;                /* 0x2f8 */
    unsigned char pad304[0xc8];
    unsigned char lastCommand;      /* 0x3c4: the one kept to be sent again; 0xff: none */
    unsigned char pad3cd[0xb7];
} DwcMatchWork;                    /* 0x47c bytes */
/* type */
enum {
    DWC_MATCH_ANYBODY,
    DWC_MATCH_FRIENDS,
    DWC_MATCH_HOST,                 /* waits for friends */
    DWC_MATCH_JOIN                  /* joins a friend who does */
};
/* state, as far as known */
enum {
    DWC_MATCH_STATE_IDLE,
    DWC_MATCH_STATE_JOINED,         /* connected, the host says what comes next (guess) */
    DWC_MATCH_STATE_FIND_SELF,      /* until this console is in the server list */
    DWC_MATCH_STATE_SEARCH,
    DWC_MATCH_STATE_REQUEST,        /* asks a player for a match */
    DWC_MATCH_STATE_LOOK_UP,        /* looks for that player's console in the server list */
    DWC_MATCH_STATE_NAT,
    DWC_MATCH_STATE_CONNECT,
    DWC_MATCH_STATE_HOST_NAT = 11,  /* the same two for the side that was asked */
    DWC_MATCH_STATE_HOST_CONNECT
};

/* Version of the commands: "dwc_mver" and the 3 in "GPCM3vMAT". */
#define DWC_MATCH_VERSION 3

/* Head of a command that came through the server list, before 4-byte values. */
typedef struct {
    unsigned char magic[4];         /* "SBCM" */
    unsigned int version;
    unsigned char command;
    unsigned char size;             /* of the values, in bytes */
    unsigned short port;            /* of the sender */
    unsigned int address;
    unsigned int profileId;
} DwcServerCommand;                 /* 0x14 bytes */

/* ---- The session (gDwcControl) ---- */

/* Events of a connection between two consoles: the Gt2Callbacks of datagrams.h, which the match
 * part hands to Gt2_ConnectToPeer. */
struct Gt2Connection;
typedef struct {
    void (*connected)(struct Gt2Connection *connection, int result, void *message, int size);
    void (*received)(struct Gt2Connection *connection, void *data, int size, int isReliable);
    void (*closed)(struct Gt2Connection *connection, int reason);
    void (*ping)(struct Gt2Connection *connection, int latency);    /* in ms */
} DwcSocketCallbacks;

/* What the match part calls; Dwc_HandleMatchResult is the only DwcMatchedCallback. */
typedef void (*DwcMatchedCallback)(int error, int isCancelled, int isSelf, int isHost,
                                   int friendIndex, void *arg);
typedef void (*DwcNewPeerCallback)(int friendIndex, void *arg);
/* The game's opinion of a server found: larger is better, not above 0 rejects it. */
typedef int (*DwcEvaluateCallback)(int serverIndex, void *arg);

typedef void (*DwcMatchCallback)(int error, int isCancelled, int arg);
/* isSelf: about this player, not about a friend (guess) */
typedef void (*DwcFriendMatchCallback)(int error, int isCancelled, int isSelf, int isHost,
                                       int friendIndex, int arg);
/* isHost: a host closed it here, or a guest lost player 0 */
typedef void (*DwcClosedCallback)(int error, int isLocal, int isHost, int playerId,
                                  int friendIndex, int arg);

typedef struct {
    void *socket;
    DwcSocketCallbacks callbacks;   /* 0x004 */
    int sendBufferSize;             /* 0x014 */
    int receiveBufferSize;          /* 0x018 */
    GpConnection *gp;               /* 0x01c */
    DwcUserData *userData;          /* 0x020 */
    int state;                      /* 0x024: DWC_SESSION_... */
    int previousState;              /* 0x028 */
    unsigned char playerId;         /* 0x02c: this player's number in the match */
    unsigned char isClosing;        /* 0x02d: this console closes all connections */
    unsigned short playerName[DWC_PLAYER_NAME_SIZE];    /* 0x02e */
    int profileId;                  /* 0x064 */
    char *gameName;                 /* 0x068 */
    char *secretKey;                /* 0x06c */
    DwcLoginCallback loginCallback; /* 0x070 */
    int loginArg;
    DwcUpdateCallback updateCallback;   /* 0x078 */
    int updateArg;
    DwcMatchCallback matchCallback; /* 0x080: for matches of type ANYBODY and FRIENDS */
    int matchArg;
    DwcFriendMatchCallback friendMatchCallback;     /* 0x088: for HOST and JOIN */
    int friendMatchArg;
    DwcClosedCallback closedCallback;   /* 0x090 */
    int closedArg;
    DwcLoginWork login;             /* 0x098 */
    DwcFriendsWork friends;         /* 0x2f8 */
    DwcMatchWork match;             /* 0x354 */
    unsigned char transfers[0x614]; /* 0x7d0: for DwcData_InitTransfers */
} DwcSession;
enum {
    DWC_SESSION_IDLE,
    DWC_SESSION_CHECKING_SERVER,
    DWC_SESSION_LOGGING_IN,
    DWC_SESSION_ONLINE,
    DWC_SESSION_UPDATING_FRIENDS,
    DWC_SESSION_MATCHING,
    DWC_SESSION_MATCHED
};

extern DwcLink *gDwcLink;
extern DwcSession *gDwcControl;
extern DwcLoginWork *gDwcLogin;
extern DwcFriendsWork *gDwcFriends;
extern void *DwcMatch_GetWork(void);
#define DWC_MATCH ((DwcMatchWork *)DwcMatch_GetWork())

/* OS_GetTick counts in steps of 64 cycles of a clock of 33514 kHz. */
#define DWC_TICKS_TO_MS(ticks) (((ticks) << 6) / 33514)

/* Used all over this part */
extern int Dwc_HasError(void);
extern void Dwc_SetError(int error, int detail);
extern void Dwc_SetSessionState(int state);
extern void *Dwc_AllocateMemory(int block, int size);
extern void Dwc_FreeMemory(int block, void *p, int size);
extern void func_02094688(const void *src, void *dst, unsigned int size);   /* copies memory */
extern int func_020aace8(const char *text);                                 /* length of a text */

#endif /* GAME_DWC_SESSION_H_ */
