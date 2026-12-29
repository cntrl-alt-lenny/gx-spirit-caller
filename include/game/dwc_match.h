/* game/dwc_match.h: online play over Nintendo Wi-Fi Connection - matchmaking, and the data sent
 * between the matched consoles.
 *
 * A console looks for strangers through the server list, waits for its friends to join it (hosts),
 * or joins one friend who hosts. The consoles talk in "match commands" (over the server list or as
 * buddy messages), find each other with NAT negotiation and open a GT2 connection. All of the
 * matching's state is in one work area, DwcMatchWork; the transfer state, DwcDataWork, is separate.
 * Dwc_InitSession sets both up.
 *
 * A profile id is the server's number for a player. A player id (0..31) is the number the consoles
 * of one match know each other by. "Peers" are the other consoles, but the arrays of peers have a
 * place for this console too. Which console stands at index 0 (the host, or this one) depends on
 * the match type and on the part this console plays.
 */
#ifndef GAME_DWC_MATCH_H_
#define GAME_DWC_MATCH_H_

#include "friend.h"

#define DWC_MATCH_MAX_PLAYERS 32
#define DWC_MATCH_VERSION 3     /* "dwc_mver", "VER" and the server command header */

/* The server keys matching reports, beside the standard player counts. */
enum {
    DWC_KEY_PID = 50,           /* "dwc_pid": ownProfileId */
    DWC_KEY_MTYPE = 51,         /* "dwc_mtype": matchType */
    DWC_KEY_MRESV = 52,         /* "dwc_mresv": reservedProfileId */
    DWC_KEY_MVER = 53,          /* "dwc_mver": DWC_MATCH_VERSION */
    DWC_KEY_EVAL = 54           /* "dwc_eval": always 1 */
};

/* OS_GetTick() ticks to milliseconds (64-bit in, 64-bit out). */
#define DWC_TICKS_TO_MSEC(ticks) (((ticks) << 6) / 0x82ea)

/* DwcMatchWork.matchType (the server key "dwc_mtype"). */
enum {
    DWC_MATCH_ANYBODY = 0,      /* strangers, found through the server list */
    DWC_MATCH_FRIENDS = 1,      /* (guess) anybody on the friend list; nothing here starts it */
    DWC_MATCH_HOST = 2,         /* wait for friends to join this console */
    DWC_MATCH_JOIN = 3          /* join one friend who is hosting */
};

/* DwcMatchWork.state. */
enum {
    DWC_STATE_NONE = 0,
    DWC_STATE_WAIT_HOST = 1,    /* in a match as a client, waiting for the host */
    DWC_STATE_WAIT_LISTED = 2,  /* waiting to show up on the server list */
    DWC_STATE_SEARCH = 3,       /* looking for a host */
    DWC_STATE_RESERVE = 4,      /* reservation asked for, waiting for the answer */
    DWC_STATE_QUERY_PEER = 5,   /* asking the server list for the peer to connect to */
    DWC_STATE_NAT = 6,          /* NAT negotiation */
    DWC_STATE_CONNECT = 7,      /* the GT2 connection is being made */
    DWC_STATE_DROPPING = 8,     /* client: a player is being dropped */
    DWC_STATE_SYNC_ANSWERED = 9, /* client: answered the host's sync, waiting for its end */
    DWC_STATE_HOSTING = 10,     /* waiting for friends to join */
    DWC_STATE_ACCEPT_NAT = 11,  /* reservation granted, NAT negotiation */
    DWC_STATE_ACCEPT_CONNECT = 12, /* reservation granted, GT2 connection */
    DWC_STATE_INTRODUCE = 13,   /* telling the new peer about the others */
    DWC_STATE_DROP_PEERS = 14,  /* host: waiting for the peers to drop a player */
    DWC_STATE_DROP_DONE = 15,   /* host: told the peers to go on */
    DWC_STATE_SYNC = 16,        /* host: match complete, waiting for every peer's answer */
    DWC_STATE_SYNC_END = 17,    /* host: waiting a moment before it finishes */
    DWC_STATE_RESTART_WAIT = 18,
    DWC_STATE_POLL_TIMEOUT = 19 /* asking the peers whether to start with fewer players */
};

/* Match commands, received by DwcMatch_HandleMatchCommand. */
enum {
    DWC_CMD_RESERVE = 1,
    DWC_CMD_RESERVE_OK = 2,
    DWC_CMD_RESERVE_DENY = 3,
    DWC_CMD_RESERVE_WAIT = 4,
    DWC_CMD_RESERVE_CANCEL = 5,
    DWC_CMD_CONNECT_DIRECT = 6, /* address and port to connect to, without NAT negotiation */
    DWC_CMD_NEW_PEER = 7,       /* host: profile id and player id of a new player */
    DWC_CMD_PEER_ENTRY = 8,     /* host: the peers, one at a time, for the new one */
    DWC_CMD_PEER_ENTRY_ACK = 9,
    DWC_CMD_MOVE = 10,          /* go and join another host */
    DWC_CMD_RESERVE_MOVED = 11, /* DWC_CMD_RESERVE after DWC_CMD_MOVE */
    DWC_CMD_ABORT = 12,
    DWC_CMD_DROP_PEER = 13,     /* host: drop a player */
    DWC_CMD_DROP_PEER_ACK = 14,
    DWC_CMD_DROP_PEER_END = 15,
    DWC_CMD_CLOSE_PEERS = 16,   /* disconnect from the listed players */
    DWC_CMD_POLL_TIMEOUT = 17,  /* has your matching time run out? */
    DWC_CMD_TIMEOUT_REPLY = 18,
    DWC_CMD_HOST_DONE = 19,     /* the host takes nobody any more: fail */
    DWC_CMD_FRIEND_CHECK = 32,  /* is the new player on your friend list? */
    DWC_CMD_PING = 0x40,
    DWC_CMD_PONG = 0x41,
    DWC_CMD_NONE = 0xff         /* no answer */
};

/* Message types between connected consoles: the game's data, and the control data of the matching
 * (DwcMatch_SendControlData). */
enum {
    DWC_MESSAGE_GAME = 1,
    DWC_CONTROL_SYNC = 2,       /* host: the match is complete (who is newest, index, player id) */
    DWC_CONTROL_SYNC_ACK = 3,   /* client: its latency */
    DWC_CONTROL_SYNC_END = 4    /* host: finished */
};

/* The result of a match: error is 0 on success; self: the result is about this console. */
typedef void (*DwcMatchedCallback)(int error, int cancelled, int self, int unk3,
                                   int friendIndex, void *arg);
typedef void (*DwcNewPeerCallback)(int friendIndex, void *arg);
/* The game's opinion of a server found: larger is better, not above 0 rejects it. */
typedef int (*DwcEvaluateCallback)(int serverIndex, void *arg);
typedef void (*DwcClosedCallback)(void *arg);

/* Dwc_GetSessionState() values that matching tests (guess at the names). */
enum {
    DWC_SESSION_MATCHING = 5,
    DWC_SESSION_MATCHED = 6
};

struct GsBrowser;               /* game/server_browser.h */
struct GsReport;                /* game/datagrams.h */

/* The NAT negotiation in progress. */
typedef struct DwcMatchNat {
    unsigned char clientIndex;  /* 0x0: 1: this console opens the connection, 0: it waits */
    unsigned char retries;      /* 0x1 */
    unsigned short port;        /* 0x2: of the peer's server entry */
    unsigned int address;       /* 0x4 */
    unsigned int cookie;        /* 0x8: 0 when none is running */
} DwcMatchNat;

/* Where to reach a peer, as DwcMatch_HandleNatResult gets it. */
typedef struct {
    unsigned char unk0;
    unsigned char unk1;
    unsigned short port;        /* 0x2: in network order */
    unsigned int address;       /* 0x4 */
} DwcNatAddress;                /* 8 bytes */

/* The players of the group to move to (DWC_CMD_MOVE), sent to the peers this console had. */
typedef struct {
    int count;                  /* 0x00: entries used in profileIds */
    int profileIds[DWC_MATCH_MAX_PLAYERS]; /* 0x04: [0] is the new host */
} DwcMatchMove;

/* The last command that may have to be sent again. */
typedef struct {
    unsigned char command;      /* 0x00: 0xff for none */
    unsigned char retries;      /* 0x01 */
    unsigned short port;        /* 0x02 */
    int address;                /* 0x04 */
    int values[DWC_MATCH_MAX_PLAYERS]; /* 0x08 */
    int profileId;              /* 0x88: the receiver */
    int count;                  /* 0x8c: of values */
    unsigned long long tick;    /* 0x90: when it was sent */
} DwcMatchResend;               /* 0x98 bytes */

/* Returned by DwcMatch_GetWork. */
typedef struct {
    void *gpConnection;         /* 0x000: buddy messages and status */
    void **socket;              /* 0x004: where the GT2 socket is kept */
    void *connectionCallbacks;  /* 0x008 */
    unsigned char connectRetries; /* 0x00c */
    unsigned char peerCount;    /* 0x00d: peers connected */
    unsigned char maskedPeerCount; /* 0x00e: peers in playerMask */
    unsigned char unk0f;
    struct GsReport *report;    /* 0x010: this console's entry on the server list */
    unsigned char memberCount;  /* 0x014: peers with a place in the match ("numplayers") */
    unsigned char matchType;    /* 0x015: DWC_MATCH_... */
    unsigned char maxMembers;   /* 0x016: peers wanted ("maxplayers") */
    unsigned char isReserved;   /* 0x017: the next place is taken by reservedProfileId */
    unsigned char unk18;        /* 0x018: 1 after DwcMatch_StopSearch */
    unsigned char unk19;
    unsigned short publicPort;  /* 0x01a */
    unsigned int publicAddress; /* 0x01c */
    int reservedProfileId;      /* 0x020: "dwc_mresv"; this console's own while it joins */
    int peerAddresses[DWC_MATCH_MAX_PLAYERS]; /* 0x024: public addresses */
    unsigned short peerPorts[DWC_MATCH_MAX_PLAYERS]; /* 0x0a4 */
    struct GsBrowser *browser;  /* 0x0e4: the server list */
    int queryWait;              /* 0x0e8: 1 or 2: query the server list again after a while */
    unsigned long long queryWaitTick; /* 0x0ec */
    int profileIds[DWC_MATCH_MAX_PLAYERS]; /* 0x0f4 */
    unsigned char unk174[8];
    unsigned char cookieRepeats; /* 0x17c: the same NAT cookie arrived again */
    unsigned char natFailures;  /* 0x17d */
    unsigned short cookieHigh;  /* 0x17e: random upper half of the cookies made here */
    unsigned int lastCookie;    /* 0x180 */
    unsigned long long natFailTick; /* 0x184 */
    unsigned long long connectWaitTick; /* 0x18c: waiting for the peer to connect */
    DwcMatchNat nat;            /* 0x194 */
    int state;                  /* 0x1a0: DWC_STATE_... */
    unsigned char introducedCount; /* 0x1a4: peer entries the new peer has answered */
    unsigned char friendCursor; /* 0x1a5: in listedFriends */
    unsigned char unk1a6;       /* only cleared here; changes the friend checks if set */
    unsigned char waitCount;    /* 0x1a7: times told to wait */
    unsigned char closeState;   /* 0x1a8: not 0 while closing: 1 to move, 2 to drop, 3 after a
                                 * connection closed */
    unsigned char isCancelling; /* 0x1a9 */
    unsigned char reserveRetries; /* 0x1aa */
    unsigned char syncRetries;  /* 0x1ab */
    unsigned char dropRetries;  /* 0x1ac */
    unsigned char pingRetries;  /* 0x1ad */
    unsigned char closeRequested; /* 0x1ae: stop taking players once hosting again */
    unsigned char unk1af;
    unsigned short latency;     /* 0x1b0: largest among the peers, in ms */
    unsigned short dropWait;    /* 0x1b2: in ms */
    unsigned short queryPort;   /* 0x1b4: of the server being asked for */
    unsigned short unk1b6;
    unsigned int queryAddress;  /* 0x1b8 */
    int reserveDeferred;        /* 0x1bc: send the reservation later */
    unsigned long long deferTick; /* 0x1c0 */
    unsigned int replyTimeout;  /* 0x1c8: in ms, 0 for none */
    unsigned long long replyTick; /* 0x1cc */
    int syncMask;               /* 0x1d4: player ids that answered the sync */
    int dropMask;               /* 0x1d8: player ids that dropped the player */
    int friendMask;             /* 0x1dc: player ids that have the new player as a friend */
    unsigned long long controlTick; /* 0x1e0: last control data sent */
    unsigned long long commandTick; /* 0x1e8: last timed peer command sent */
    unsigned long long restartTick; /* 0x1f0 */
    unsigned long long hostSeenTick; /* 0x1f8 */
    int ownProfileId;           /* 0x200: "dwc_pid" */
    int requestProfileId;       /* 0x204: whom the reservation was asked from, or whom
                                 * the server list was asked for (this console too) */
    int moveProfileId;          /* 0x208: the host to move to */
    int subjectProfileId;       /* 0x20c: whom the next result is about, 0 for this console */
    int connectAddresses[DWC_MATCH_MAX_PLAYERS]; /* 0x210 */
    unsigned short connectPorts[DWC_MATCH_MAX_PLAYERS]; /* 0x290 */
    unsigned char playerIds[DWC_MATCH_MAX_PLAYERS]; /* 0x2d0 */
    unsigned int playerMask;    /* 0x2f0: bit per player id: fully in the match */
    const char *gameName;       /* 0x2f4 */
    const char *secretKey;      /* 0x2f8 */
    const DwcRecord *friendList; /* 0x2fc */
    int friendCount;            /* 0x300 */
    unsigned char listedFriends[64]; /* 0x304: indices into friendList (never filled here) */
    int listedFriendCount;      /* 0x344 */
    DwcMatchMove move;          /* 0x348 */
    DwcMatchResend resend;      /* 0x3cc */
    DwcMatchedCallback matchedCallback; /* 0x464 */
    void *matchedArg;           /* 0x468 */
    DwcNewPeerCallback newPeerCallback; /* 0x46c */
    void *newPeerArg;           /* 0x470 */
    DwcEvaluateCallback evaluateCallback; /* 0x474 */
    void *evaluateArg;          /* 0x478 */
    DwcClosedCallback closedCallback; /* 0x47c */
    void *closedArg;            /* 0x480 */
} DwcMatchWork;                 /* 0x484 bytes */

#define DWC_MATCH ((DwcMatchWork *)DwcMatch_GetWork())

/* Matching option 0: after `timeout` ms start with as few as `minPlayers` players. */
typedef struct {
    unsigned char isEnabled;    /* 0x00 */
    unsigned char minPlayers;   /* 0x01: counting this console */
    unsigned char pollCount;    /* 0x02: DWC_CMD_POLL_TIMEOUT rounds sent */
    unsigned char pad03;
    unsigned int timeout;       /* 0x04: in ms */
    unsigned int repliedMask;   /* 0x08: player ids that answered */
    unsigned int expiredMask;   /* 0x0c: player ids whose time has run out too */
    unsigned long long startTick; /* 0x10 */
    unsigned long long pollTick; /* 0x18 */
} DwcMatchTimeout;              /* 0x20 bytes */

/* Matching option 1: once the host has made a match it takes nobody else. */
typedef struct {
    unsigned char isEnabled;
    unsigned char isDone;       /* later reservations get DWC_CMD_HOST_DONE */
    unsigned short unk2;
} DwcMatchOnce;

/* The server keys the game adds: ids DWC_KEY_FIRST and up. DwcMatch_RegisterIntKey and
 * DwcMatch_RegisterTextKey reach the members through one symbol each. */
#define DWC_KEY_FIRST 100
#define DWC_KEY_COUNT 154

typedef struct {
    unsigned char id;           /* 0 for a free entry */
    unsigned char isText;
    unsigned short unk2;
    char *name;
    const void *value;          /* the text, or a pointer to the int */
} DwcMatchKey;                  /* 12 bytes */

/* The header of a match command sent through the server list; the values follow. */
typedef struct {
    unsigned char magic[4];     /* 0x00: "SBCM" */
    int version;                /* 0x04: 3 */
    unsigned char command;      /* 0x08: DWC_CMD_... */
    unsigned char size;         /* 0x09: bytes of values */
    unsigned short port;        /* 0x0a: the sender's public port */
    int address;                /* 0x0c: the sender's public address */
    int profileId;              /* 0x10: the sender */
} DwcServerCommandHeader;       /* 0x14 bytes */

/* The user data a connection carries (Gt2_SetConnectionData). */
typedef struct DwcConnectionInfo {
    unsigned char slot;         /* in the table of connections */
    unsigned char playerId;
    unsigned short unk2;
    int unk4;
} DwcConnectionInfo;            /* 8 bytes */

/* DwcDataPlayer.receiveState. */
enum {
    DWC_DATA_NO_BUFFER = 0,     /* only control data is taken */
    DWC_DATA_WAIT_HEADER = 1,
    DWC_DATA_BODY = 2,
    DWC_DATA_CONTROL = 3,
    DWC_DATA_DISCARD = 4        /* the message does not fit the buffer */
};

/* The transfer to and from one player. */
typedef struct DwcDataPlayer {
    const unsigned char *sendData; /* 0x00 */
    unsigned char *receiveBuffer; /* 0x04 */
    int receiveBufferSize;      /* 0x08 */
    int sentLength;             /* 0x0c */
    int receivedLength;         /* 0x10 */
    int sendLength;             /* 0x14 */
    int messageLength;          /* 0x18: of the message being received */
    unsigned char sendState;    /* 0x1c: 1 while a message is being sent in pieces */
    unsigned char receiveState; /* 0x1d: DWC_DATA_... */
    unsigned char previousState; /* 0x1e: receiveState before the last header */
    unsigned char pad1f[3];
    unsigned short messageType; /* 0x22: DWC_MESSAGE_GAME or DWC_CONTROL_... */
    unsigned long long receiveTick; /* 0x24 */
    unsigned int timeout;       /* 0x2c: in ms, 0 for none */
} DwcDataPlayer;                /* 0x30 bytes */

typedef struct {
    DwcDataPlayer players[DWC_MATCH_MAX_PLAYERS];
    void (*sendCallback)(int size, int playerId); /* 0x600 */
    void (*receiveCallback)(int playerId, void *data, int size); /* 0x604 */
    void (*timeoutCallback)(int playerId); /* 0x608 */
    void (*pingCallback)(int latency, int playerId); /* 0x60c */
    unsigned short sendChunk;   /* 0x610: the most sent in one piece */
    unsigned short unk612;
} DwcDataWork;                  /* 0x614 bytes */

/* The player's Wi-Fi Connection data, as saved. */
typedef struct DwcUserData {
    int size;                   /* 0x00: 0x40 */
    DwcRecord tempLoginId;      /* 0x04: used until the account exists */
    DwcRecord loginId;          /* 0x10 */
    int profileId;              /* 0x1c */
    unsigned int flags;         /* 0x20: bit 0: changed, to be saved */
    unsigned int gameCode;      /* 0x24 (guess) */
    unsigned int unk28[5];
    unsigned int crc;           /* 0x3c */
} DwcUserData;                  /* 0x40 bytes */

extern DwcMatchTimeout *gDwcMatchTimer; /* option 0, 0 until it is first set */
extern DwcMatchOnce gDwcMatchOnce;     /* option 1 */
extern char *gDwcMatchExtraFilter;            /* the game's own search filter, or 0 */
extern DwcDataWork *gDwcDataWork;

/* The work area and its state. */
void *DwcMatch_GetWork(void);
void DwcMatch_SetState(int state);

/* Starting and ending. */
void DwcMatch_ConfigureMatch(int matchType, int maxMembers, DwcMatchedCallback callback,
                             void *arg);
void DwcMatch_ResetMatch(int mode);
void DwcMatch_StopSearch(void);
void DwcMatch_Fail(int kind, int detail);
void DwcMatch_CancelMatch(void);
void DwcMatch_FinishCancellation(void);
void DwcMatch_CancelOrRestartMatch(int action);
void DwcMatch_RestartPeerMatch(void);
void DwcMatch_CloseAllPeers(void);
int DwcMatch_InitServerReporting(int profileId);       /* start reporting to the server list */

/* Searching and reserving. */
int DwcMatch_QueryServers(int profileId);
int DwcMatch_PublishHostCapacity(void);
int DwcMatch_HasListedFriend(int profileId);
int DwcMatch_PassesFriendFilter(int *profileIds, unsigned int count); /* are they friends? see there for unk1a6 */
int DwcMatch_RequestNextFriendMatch(int a, int b, int profileId);
int DwcMatch_RetrySearch(void *arg);
int DwcMatch_RequestMatch(int profileId, int sendLater); /* send the reservation */
int DwcMatch_StartAddingClient(int profileId, int address, int port); /* grant one */
unsigned char DwcMatch_EvaluateMatchRequest(int profileId, int address, int port, int matchType,
                            int moved); /* judge one */
void DwcMatch_StoreSenderIdList(unsigned int hostProfileId, unsigned int *values); /* fill in DwcMatchMove */
void DwcMatch_ResetActiveTimer(int keepStart);      /* restart the matching timer of option 0 */

/* Commands and control data. */
int DwcMatch_SendMatchCommand(unsigned char command, int profileId, int address, int port,
                              const int *values, int count);
int DwcMatch_SendServerCommand(int command, unsigned int address, int port, const int *values,
                               int count);
int DwcMatch_SendTimedPeerCommand(int profileId, unsigned char command);
int DwcMatch_CheckCommandResult(int result);
void DwcMatch_SendControlData(int playerId, int kind);
void DwcMatch_HandleControlData(int playerId, int kind, unsigned char *data);

/* Connecting. */
int DwcMatch_StartPeerConnection(int clientIndex, unsigned int cookie, void *server);
int DwcMatch_StartNatNegotiation(DwcMatchNat *nat);
void DwcMatch_HandleNatResult(int result, int unused, DwcNatAddress *found, DwcMatchNat *nat);
int DwcMatch_FindPlayerId(int profileId, int includeIndexZero);
int DwcMatch_FindFreePlayerId(void);
int DwcMatch_GetPeerMask(int fromPlayerMask);
int DwcMatch_DropUnselectedPeers(int mask);

/* Steps of the matching. What their results mean differs: see each function. */
int DwcMatch_HandleConnectedCommands(int profileId, int command, int value); /* the drop-peer commands */
int DwcMatch_CheckSyncTimeouts(void);                /* time-outs of the sync states */
int DwcMatch_CheckPeerCommandTimeouts(void);
void DwcMatch_PollPeerTimers(void);               /* option 0: poll the peers when the time is up */
void DwcMatch_ResetResendTimer(void);               /* the host was heard from */
int DwcMatch_ClosePlayerConnection(int profileId);       /* drop one player */
int DwcMatch_RetryMatch(void);                /* go to moveProfileId, or start over */
int DwcMatch_CancelPendingPlayer(void);                /* send DWC_CMD_ABORT to whoever reserved */
void DwcMatch_AdvancePeerSetup(unsigned int action); /* introduce the peers and finish the match */
int DwcMatch_SendHostChangeAndDisconnect(void);                /* send DWC_CMD_MOVE to the peers */
int DwcMatch_RestartOrFail(int unused);          /* give up on the host */
int DwcMatch_RecoverPeerFailure(int profileId);       /* give up on one peer */
int DwcMatch_CancelPeerRequest(int profileId);       /* send DWC_CMD_RESERVE_CANCEL */
void DwcMatch_ClearPendingCommand(void);               /* forget the command to send again */

/* Data transfer. */
DwcDataPlayer *DwcData_GetPlayerSlot(int playerId);
unsigned char DwcData_GetReceiveState(int playerId);
unsigned char DwcData_GetSendState(int playerId);
int DwcData_GetSendSpace(int playerId);
int DwcData_CanSendMessage(int playerId, int type);
void DwcData_WriteMessageHeader(char *header, int type, int size);
void DwcData_SendToPlayer(int playerId, void *data, int size, int reliable); /* (guess) */
void DwcData_ProcessReceivedChunk(int playerId, void *data, int size); /* a piece of a message body */
void DwcData_ReceiveControlData(int playerId, unsigned char *data, int size);

#endif /* GAME_DWC_MATCH_H_ */
