/* game/buddy_service.h: the client of the online buddy service (Gp_ and Gpi_ functions), with the
 * growing array (DArray_) and the hash table (GsHash_) it is built on.
 *
 * One connection goes to the server. Requests and answers are texts of the form \key\value\...,
 * and end with \final\. A request that waits for an answer is an operation in a list. Buddies who
 * are online can also be reached directly: those connections are the peers.
 *
 * Names come from the keys of the protocol and from the texts of the assertions. (guess) marks a
 * name that has only the use of the member behind it. */
#ifndef GAME_BUDDY_SERVICE_H_
#define GAME_BUDDY_SERVICE_H_

#include "../game/runtime_length.h"
/* ---- Growing array and hash table ---- */

typedef struct DArray {
    int count;
    int capacity;
    int elemSize;
    int growBy;                         /* slots added when the array is full */
    void (*disposeItem)(void *item);    /* 0x10: may be null */
    char *list;
} DArray;                               /* 0x18 bytes */

typedef int (*HashFunction)(void *item, int bucketCount);
typedef int (*CompareFunction)(void *a, void *b);

typedef struct HashTable {
    DArray **buckets;
    int bucketCount;
    void (*disposeItem)(void *item);
    HashFunction hash;
    CompareFunction compare;            /* 0x10 */
} HashTable;                            /* 0x14 bytes */

/* ---- Values ---- */

/* What the functions return, and the first word of most answers. */
enum {
    GP_NO_ERROR = 0,
    GP_OUT_OF_MEMORY = 1,
    GP_INVALID_CALL = 2,                /* invalid argument, or already disconnected */
    GP_CONNECTION_FAILED = 3,           /* socket error, or data that cannot be read */
    GP_SERVER_ERROR = 4                 /* an error answer of the server, or no connection to it */
};

enum { GP_NON_FATAL = 0, GP_FATAL = 1 };

/* GpConnection.errorCode. Others come from the server (\err\). */
enum {
    GP_ERROR_UNEXPECTED_DATA = 1,
    GP_ERROR_SOCKET = 5,
    GP_ERROR_CONNECTION_CLOSED = 7,
    GP_ERROR_CONNECTION_REFUSED = 0x107,
    GP_ERROR_SERVER_NOT_AUTHENTIC = 0x108,
    GP_ERROR_SEARCH_CONNECTION = 0xd01
};

/* GpConnection.connectState. Gpi_PollConnection also puts 0, 3 or 4 of these in `state`. */
enum {
    GPI_NOT_CONNECTED,
    GPI_CONNECTING,
    GPI_NEGOTIATING,
    GPI_CONNECTED,
    GPI_DISCONNECTED
};

/* GpOperation.type */
enum {
    OPERATION_LOGIN,
    OPERATION_NEW_PROFILE,              /* answer \npr\ */
    OPERATION_GET_PROFILE,
    OPERATION_SEARCH,
    OPERATION_4                         /* answer \rn\ */
};

/* GpOperation.state of a login */
enum {
    LOGIN_WAIT_CHALLENGE = 1,
    LOGIN_WAIT_LOGIN = 2,
    LOGIN_WAIT_NEW_USER = 3
};

/* GpOperation.state of a search */
enum {
    SEARCH_CONNECTING = 1,
    SEARCH_WAIT_ANSWER = 4,
    SEARCH_DONE = 5
};

/* GpSearch.type: the request that is sent */
enum {
    SEARCH_PROFILES = 1,                /* \search\ */
    SEARCH_EMAIL_VALID = 2,             /* \valid\ */
    SEARCH_NICKS = 3,                   /* \nicks\ */
    SEARCH_PRODUCT_PLAYERS = 4,         /* \pmatch\ */
    SEARCH_CHECK_USER = 5,              /* \check\ */
    SEARCH_NEW_USER = 6,                /* \newuser\ */
    SEARCH_OTHERS = 7,                  /* \others\ */
    SEARCH_UNIQUE_NICKS = 8             /* \uniquesearch\ */
};

/* GpProfileSearchReply.more */
enum { GP_SEARCH_MORE = 0x600, GP_SEARCH_COMPLETE = 0x601 };

/* GpPeer.state */
enum {
    GPI_PEER_NOT_CONNECTED = 100,
    PEER_WAIT_PROFILE = 101,            /* asked the server for the profile */
    PEER_HAS_PROFILE = 102,
    PEER_CONNECTING = 103,
    GPI_PEER_WAITING = 104,             /* waits for \auth\, or for the answer to it */
    PEER_CONNECTED = 105,
    PEER_CLOSED = 106                   /* Gpi_UpdatePeers removes it */
};

/* The type of a buddy message (\bm\). */
enum {
    BUDDY_MESSAGE_TEXT = 1,
    BUDDY_MESSAGE_REQUEST = 2,          /* wants to become a buddy */
    BUDDY_MESSAGE_STATUS = 100,
    BUDDY_MESSAGE_101 = 101,            /* a number |p| and a text |l| */
    BUDDY_MESSAGE_PING = 102,           /* answered with 103 (guess) */
    BUDDY_MESSAGE_PONG = 103            /* (guess) */
};

/* The fields for Gp_SetProfileField. E-mail, password and the numbers about the player's computer
 * are sent with \updateui\, the others with \updatepro\. */
enum {
    GP_FIELD_NICK = 0x700,
    GP_FIELD_UNIQUE_NICK = 0x701,
    GP_FIELD_EMAIL = 0x702,
    GP_FIELD_PASSWORD = 0x703,
    GP_FIELD_FIRST_NAME = 0x704,
    GP_FIELD_LAST_NAME = 0x705,
    GP_FIELD_ICQUIN = 0x706,
    GP_FIELD_HOMEPAGE = 0x707,
    GP_FIELD_ZIP_CODE = 0x708,
    GP_FIELD_COUNTRY_CODE = 0x709,
    GP_FIELD_SEX = 0x70b,
    GP_FIELD_CPU_BRAND_ID = 0x70c,
    GP_FIELD_CPU_SPEED = 0x70d,
    GP_FIELD_MEMORY = 0x70e,
    GP_FIELD_VIDEO_CARD_1_STRING = 0x70f,
    GP_FIELD_VIDEO_CARD_1_RAM = 0x710,
    GP_FIELD_VIDEO_CARD_2_STRING = 0x711,
    GP_FIELD_VIDEO_CARD_2_RAM = 0x712,
    GP_FIELD_CONNECTION_ID = 0x713,
    GP_FIELD_CONNECTION_SPEED = 0x714,
    GP_FIELD_HAS_NETWORK = 0x715,
    GP_FIELD_OS_STRING = 0x716,
    GP_FIELD_AIM = 0x717,
    GP_FIELD_PIC = 0x718,
    GP_FIELD_OCC = 0x719,
    GP_FIELD_IND = 0x71a,
    GP_FIELD_INC = 0x71b,
    GP_FIELD_MAR = 0x71c,
    GP_FIELD_CHC = 0x71d,
    GP_FIELD_I1 = 0x71e
};

/* GpConnection.callbacks */
enum {
    GP_CALLBACK_ERROR,
    GP_CALLBACK_BUDDY_REQUEST,
    GP_CALLBACK_BUDDY_STATUS,
    GP_CALLBACK_BUDDY_MESSAGE,
    GP_CALLBACK_4,                      /* message type 101 */
    GP_CALLBACK_5,                      /* not used by the functions seen */
    GP_CALLBACK_COUNT
};

/* GpQueuedCallback.kind: 2, 3, 4, 7, 8 and 9 tell Gpi_InvokeCallback which blocks to free with
 * the answer; kind 1 is also called while another operation is waited for. */
enum {
    CALLBACK_PLAIN = 0,
    CALLBACK_ERROR = 1,
    CALLBACK_BUDDY_MESSAGE = 2,
    CALLBACK_NICKS = 3,
    CALLBACK_PRODUCT_PLAYERS = 4,
    CALLBACK_BUDDY_STATUS = 5,
    CALLBACK_BUDDY_REQUEST = 6,
    CALLBACK_OTHERS = 8,
    CALLBACK_UNIQUE_NICKS = 9
};

/* Size of each text with its final zero. */
#define GP_NICK_SIZE 31
#define GP_UNIQUE_NICK_SIZE 21
#define GP_EMAIL_SIZE 51
#define GP_PASSWORD_SIZE 31
#define GP_FIRST_NAME_SIZE 31
#define GP_LAST_NAME_SIZE 31
#define GP_HOMEPAGE_SIZE 76
#define GP_ZIP_CODE_SIZE 11
#define GP_COUNTRY_CODE_SIZE 3
#define GP_PLACE_SIZE 128
#define GP_AIM_SIZE 51
#define GP_CD_KEY_SIZE 65
#define GP_STATUS_SIZE 256              /* status text and location text */
#define GP_REASON_SIZE 1025
#define GP_ERROR_MESSAGE_SIZE 256
#define GP_AUTH_TOKEN_SIZE 256
#define GP_DIGEST_SIZE 33               /* 32 hex digits */

/* ---- Structures ---- */

typedef struct GpConnection GpConnection;

/* The function of the game that gets an answer. */
typedef void (*GpCallbackFunction)(GpConnection **connection, void *reply, void *user);

typedef struct {
    GpCallbackFunction function;
    void *user;
} GpCallback;

/* Bytes to send, or received. `buffer` has one byte more than `capacity`, for a final zero. */
typedef struct GpBuffer {
    char *buffer;
    int capacity;
    int len;
    int pos;                            /* bytes of it already sent or handled */
} GpBuffer;                             /* 0x10 bytes */

typedef struct GpOperation GpOperation;
struct GpOperation {
    int type;                           /* OPERATION_... */
    void *data;                         /* GpLogin or GpSearch, or null */
    int wait;                           /* not 0: waited for; also 1 for a stored profile */
    GpCallback callback;                /* 0x0c */
    int state;                          /* 0x14: LOGIN_... or SEARCH_... */
    int id;                             /* 0x18: \id\; a login has 1, the others count from 2 */
    int result;                         /* GP_...; not 0: failed */
    GpOperation *next;                  /* 0x20 */
};                                      /* 0x24 bytes */

/* The data of OPERATION_LOGIN. */
typedef struct {
    char serverChallenge[0x80];
    char clientChallenge[GP_DIGEST_SIZE];   /* 0x80: 32 random letters and digits */
    char passwordDigest[GP_DIGEST_SIZE];    /* 0xa1 */
    char authToken[GP_AUTH_TOKEN_SIZE];     /* 0xc2: \authtoken\, or empty */
    char tokenPassword[GP_AUTH_TOKEN_SIZE]; /* 0x1c2: replaces the password with it (guess) */
    char cdKey[GP_CD_KEY_SIZE];             /* 0x2c2: \cdkeyenc\ */
    char pad303;
    int createUser;                         /* 0x304: send \newuser\ before the login */
} GpLogin;                                  /* 0x308 bytes */

/* The data of OPERATION_SEARCH: a connection of its own to the search server. */
typedef struct {
    int type;                           /* SEARCH_... */
    int socket;
    GpBuffer inputBuffer;               /* 0x08 */
    GpBuffer outputBuffer;              /* 0x18 */
    char nick[GP_NICK_SIZE];            /* 0x28 */
    char uniqueNick[GP_UNIQUE_NICK_SIZE];   /* 0x47 */
    char email[GP_EMAIL_SIZE];          /* 0x5c */
    char firstName[GP_FIRST_NAME_SIZE]; /* 0x8f */
    char lastName[GP_LAST_NAME_SIZE];   /* 0xae */
    char password[GP_PASSWORD_SIZE];    /* 0xcd */
    char cdKey[0x44];                   /* 0xec: the true size is not known */
    int icquin;                         /* 0x130 */
    int skip;                           /* 0x134: results already seen */
    int productId;                      /* 0x138 */
    int processing;                     /* 0x13c: Gpi_ProcessSearches is busy with it */
    int remove;                         /* 0x140: finished, the operation can go */
} GpSearch;                             /* 0x144 bytes */

/* What the server tells about a buddy. */
typedef struct {
    int index;                          /* the number the game asks for a buddy by */
    int status;                         /* |s| */
    char *statusString;                 /* |ss| */
    char *locationString;               /* |ls| */
    unsigned int address;               /* 0x10: |ip| */
    int port;                           /* |p| */
} GpBuddy;                              /* 0x18 bytes */

/* A profile as it is kept. The members without a comment have the key of their name. */
typedef struct {
    char *nick;
    char *uniqueNick;
    char *email;
    char *firstName;
    char *lastName;                     /* 0x10 */
    char *homepage;
    int icquin;
    char zipCode[GP_ZIP_CODE_SIZE];     /* 0x1c */
    char countryCode[GP_COUNTRY_CODE_SIZE];     /* 0x27 */
    float longitude;                    /* 0x2c: \lon\ */
    float latitude;                     /* 0x30: \lat\ */
    char place[GP_PLACE_SIZE];          /* 0x34: \loc\ */
    int birthDay;                       /* 0xb4: day, month and year come from \birthday\ */
    int birthMonth;
    int birthYear;
    int sex;                            /* 0xc0:0x500, 0x501, or 0x502 for unknown */
    int pmask;
    char *aim;                          /* 0xc8 */
    int pic;
    int occ;
    int ind;
    int inc;
    int mar;
    int chc;                            /* 0xe0 */
    int i1;
    int o1;
    int conn;
} GpProfileInfo;                        /* 0xf0 bytes */

/* The answer to Gp_RequestProfile: the same with the texts in it. */
typedef struct {
    int result;
    int profileId;
    char nick[GP_NICK_SIZE];            /* 0x08 */
    char uniqueNick[GP_UNIQUE_NICK_SIZE];   /* 0x27 */
    char email[GP_EMAIL_SIZE];          /* 0x3c */
    char firstName[GP_FIRST_NAME_SIZE]; /* 0x6f */
    char lastName[GP_LAST_NAME_SIZE];   /* 0x8e */
    char homepage[GP_HOMEPAGE_SIZE];    /* 0xad */
    int icquin;                         /* 0xfc */
    char zipCode[GP_ZIP_CODE_SIZE];     /* 0x100 */
    char countryCode[GP_COUNTRY_CODE_SIZE];     /* 0x10b */
    float longitude;                    /* 0x110 */
    float latitude;
    char place[GP_PLACE_SIZE];          /* 0x118 */
    int birthDay;                       /* 0x198 */
    int birthMonth;
    int birthYear;
    int sex;
    int pmask;
    char aim[GP_AIM_SIZE];              /* 0x1ac */
    int pic;                            /* 0x1e0 */
    int occ;
    int ind;
    int inc;
    int mar;
    int chc;
    int i1;
    int o1;
    int conn;                           /* 0x200 */
} GpProfileReply;                       /* 0x204 bytes */

/* An entry of the profile table. With buddy, info and both signatures null it counts as unused
 * (Gpi_IsProfileUnused). */
typedef struct GpProfile {
    int profileId;
    int userId;
    GpBuddy *buddy;                     /* null: not a buddy */
    GpProfileInfo *info;                /* null: not loaded */
    char *authSignature;                /* 0x10: from a buddy request, sent back as \sig\ */
    int requestCount;                   /* buddy requests not yet answered */
    char *peerSignature;                /* 0x18: from the profile (\sig\), for a peer connection */
} GpProfile;                            /* 0x1c bytes */

typedef struct GpPeer GpPeer;
struct GpPeer {
    int state;                          /* GPI_PEER_... or PEER_... */
    int isOutgoing;                     /* 1: we connect, 0: the other side did */
    int socket;                         /* -1: none */
    int profileId;                      /* -1: not known yet */
    int timeout;                        /* 0x10: closed after this time, in seconds */
    int refusals;                       /* \anack\ received; the second ends the attempt */
    GpBuffer inputBuffer;               /* 0x18 */
    GpBuffer outputBuffer;              /* 0x28 */
    DArray *messages;                   /* 0x38: of 0x18 bytes each, sent when connected */
    GpPeer *next;
};                                      /* 0x40 bytes */
#define PEER_TIMEOUT_SECONDS 300

/* An item of GpPeer.messages. */
typedef struct {
    GpBuffer buffer;                    /* the whole message, with its keys */
    int type;                           /* 0x10: BUDDY_MESSAGE_... */
    int textStart;                      /* where the text begins in the buffer */
} GpPeerMessage;                        /* 0x18 bytes */

/* What Gpi_FindBuddyByIndex looks for, and the result. */
typedef struct {
    int index;
    GpProfile *found;
} GpBuddySearch;

/* Names a transfer between two peers (\xfer\); an answer repeats it. */
typedef struct {
    int unk0;
    unsigned int unk4, unk8;
} GpTransferId;

/* An answer that waits until the game's function is called with it. */
typedef struct GpQueuedCallback GpQueuedCallback;
struct GpQueuedCallback {
    GpCallback callback;
    void *reply;
    int kind;                           /* CALLBACK_... */
    int operationId;                    /* 0x10: 0 for none */
    GpQueuedCallback *next;
};                                      /* 0x18 bytes */

typedef struct {
    HashTable *table;                   /* of GpProfile, by profileId */
    int count;                          /* profiles added; not lowered on removal */
    int numBuddies;
} GpProfileList;

struct GpConnection {
    char errorMessage[GP_ERROR_MESSAGE_SIZE];
    int keepProfiles;                   /* 0x100: store the profiles that are received */
    int keepBuddies;                    /* 0x104: keep buddies when disconnecting (guess) */
    int isIdle;                         /* 0x108: calls succeed with dummy results (guess) */
    int firewall;                       /* 0x10c: 1: \firewall\1, no socket listens for peers */
    char nick[GP_NICK_SIZE];            /* 0x110 */
    char uniqueNick[GP_UNIQUE_NICK_SIZE];   /* 0x12f */
    char email[GP_EMAIL_SIZE];          /* 0x144 */
    char password[GP_PASSWORD_SIZE];    /* 0x177 */
    int sessionKey;                     /* 0x198 */
    int userId;                         /* 0x19c */
    int profileId;                      /* 0x1a0 */
    GpCallback callbacks[GP_CALLBACK_COUNT];    /* 0x1a4 */
    int socket;                         /* 0x1d4 */
    int connectState;                   /* 0x1d8: GPI_... */
    GpBuffer inputBuffer;               /* 0x1dc */
    char *line;                         /* 0x1ec: the message that is handled */
    int lineCapacity;                   /* 0x1f0 */
    GpBuffer outputBuffer;              /* 0x1f4 */
    int peerSocket;                     /* 0x204: listens for peers; -1: none */
    int peerPort;                       /* 0x208: in network byte order */
    int nextOperationId;                /* 0x20c */
    int numSearches;                    /* 0x210 */
    int status;                         /* 0x214: what the buddies see */
    char statusString[GP_STATUS_SIZE];  /* 0x218 */
    char locationString[GP_STATUS_SIZE];    /* 0x318 */
    int errorCode;                      /* 0x418 */
    int hadFatalError;                  /* 0x41c: Gpi_ProcessConnection then disconnects */
    int unk420;                         /* set to 0 only */
    GpOperation *operations;            /* 0x424 */
    GpProfileList profileList;          /* 0x428 */
    GpPeer *peers;                      /* 0x434 */
    GpQueuedCallback *firstCallback;    /* 0x438 */
    GpQueuedCallback *lastCallback;     /* 0x43c */
    GpBuffer profileUpdates;            /* 0x440: fields to send with \updatepro\ */
    GpBuffer userUpdates;               /* 0x450: fields to send with \updateui\ */
    void *unk460;                       /* freed with the connection */
    int unk464, unk468;
    int productId;                      /* 0x46c */
    int namespaceId;                    /* 0x470 */
    char loginLt[0x19];                 /* 0x474: \lt\ of the login answer */
};                                      /* 0x490 bytes */

/* The answer to a login. */
typedef struct {
    int result;
    int profileId;
    char uniqueNick[GP_UNIQUE_NICK_SIZE];
} GpLoginReply;                         /* 0x20 bytes */

/* The answer to OPERATION_NEW_PROFILE. */
typedef struct {
    int result;
    int profileId;
} GpNewProfileReply;

typedef struct {
    int profileId;
    char nick[GP_NICK_SIZE];            /* 0x04 */
    char uniqueNick[GP_UNIQUE_NICK_SIZE];   /* 0x23 */
    char firstName[GP_FIRST_NAME_SIZE]; /* 0x38 */
    char lastName[GP_LAST_NAME_SIZE];   /* 0x57 */
    char email[GP_EMAIL_SIZE];          /* 0x76 */
} GpProfileMatch;                       /* 0xac bytes */

/* The answer to SEARCH_PROFILES. The function called may set `more` to GP_SEARCH_COMPLETE to stop
 * the search. */
typedef struct {
    int result;
    int count;
    int more;                           /* GP_SEARCH_... */
    GpProfileMatch *matches;
} GpProfileSearchReply;                 /* 0x10 bytes */

/* GpCallbackFunction with the type of the answer. The client keeps these as GpCallbackFunction (the
 * Gp_ functions cast them) and calls them with the answer as a void *: the same value passes. */
typedef void (*GpLoginCallback)(GpConnection **connection, GpLoginReply *reply, void *user);
typedef void (*GpProfileCallback)(GpConnection **connection, GpProfileReply *reply, void *user);
typedef void (*GpSearchCallback)(GpConnection **connection, GpProfileSearchReply *reply,
                                 void *user);

/* ---- Functions ---- */

void *DArray_CreateArray(int elemSize, int capacity, void (*disposeItem)(void *item));
void DArray_FreeArray(DArray *array);
void *DArray_GetItem(DArray *array, int index);
int DArray_GetCount(void *array);
int DArray_FindIndex(DArray *array, void *key, CompareFunction compare, int start, int isSorted);
void DArray_AppendItem(DArray *array, void *item);
void DArray_ReplaceItem(DArray *array, void *item, int index);
void DArray_DeleteItem(DArray *array, int index);
void DArray_DisposeItem(DArray *array, int index);
void DArray_CopyIntoSlot(DArray *array, void *item, int index);
void *GsHash_FindItem(HashTable *table, void *key);
int GsHash_DeleteItem(HashTable *table, void *key);
void GsHash_SetItem(HashTable *table, void *item);
void GsHash_FreeTable(HashTable *table);

void *GsMem_Alloc(int size);
void GsMem_Free(void *block);
void *GsMem_ResizeBlock(void *block, int size);
void Assert_Fail(const char *expr, const char *file, const char *func, int line);
char *Gs_DuplicateString(void *text);
void Gs_FormatDigestHex(char *data, int size, char *out);
int Gs_GetSeconds(int *out);
void Gs_Sleep(unsigned int milliseconds);
int Gs_ShutDownSocket(int socket, int unused);
int Gs_CloseSocket(int socket);
/* Runtime_GetStringLength  the length */
char *Gs_LowercaseString(char *text);        /* maps each letter by a table; for e-mail addresses */

int Gp_ConnectWithTwoStrings(GpConnection **connection, char *authToken, char *tokenPassword,
                             int firewall, int wait, GpLoginCallback callback, void *user);
int Gp_RequestProfile(GpConnection **connection, int profileId, int useStored, int wait,
                      GpProfileCallback callback, void *user);
int Gp_SearchProfiles(GpConnection **connection, char *nick, char *uniqueNick, char *email,
                      char *firstName, char *lastName, int icquin, int wait,
                      GpSearchCallback callback, void *user);

void Gpi_CopyString(char *dst, char *src, int capacity);
int Gpi_CopyCommandValue(char *line, char *key, char *out, int size);
int Gpi_ReadNextField(GpConnection **connection, char *text, int *offset, char *key, char *value);
void Gpi_IgnoreDebugMessage(int connection, ...);
void Gpi_SetError(GpConnection **connection, int errorCode, char *message);
void Gpi_SetErrorString(GpConnection **connection, char *message);
void Gpi_QueueError(GpConnection **connection, int result, int fatal);
int Gpi_HandleServerError(GpConnection **connection, char *line, int queueError);
int Gpi_QueueCallback(GpConnection **connection, GpCallback callback, void *reply,
                      GpOperation *operation, int kind);
/* Calls the function of an item, then frees the answer and the item. */
void Gpi_InvokeCallback(GpConnection **connection, GpQueuedCallback *item);

int Gpi_AppendString(GpConnection **connection, GpBuffer *buffer, char *text);
int Gpi_AppendInt(GpConnection **connection, GpBuffer *buffer, int value);
int Gpi_AppendChar(GpConnection **connection, GpBuffer *buffer, char letter);
int Gpi_AppendBytes(GpConnection **connection, GpBuffer *buffer, const char *data, int size);
int Gpi_FlushOutputBuffer(GpConnection **connection, int socket, GpBuffer *outputBuffer,
                          int *isClosed, int compact, char *name);
int Gpi_FillInputBuffer(GpConnection **connection, int socket, GpBuffer *inputBuffer,
                        int *bytesRead, int *isClosed, char *name);
int Gpi_SendSocketBytes(GpConnection **connection, int socket, const void *data, int size,
                        int *isClosed, int *bytesSent, char *name);
int Gpi_PollConnection(GpConnection **connection, int socket, int *state);

int Gpi_InitConnection(GpConnection **out, int productId, int namespaceId);
int Gpi_ResetConnection(GpConnection **connection);
void Gpi_FreeConnection(GpConnection **connection);
int Gpi_StartConnection(GpConnection **connection, char *nick, char *uniqueNick, char *email,
                        char *password, char *authToken, char *tokenPassword, char *cdKey,
                        int firewall, int createUser, int wait, GpCallbackFunction callback,
                        void *user);
int Gpi_OpenConnectionSockets(GpConnection **connection, GpOperation *operation);
int Gpi_PollServerConnect(GpConnection **connection);
int Gpi_ProcessConnection(GpConnection **connection, int operationId);
int Gpi_ProcessServerMessages(GpConnection **connection);
void Gpi_Disconnect(GpConnection **connection, int sendLogout);
int Gpi_AppendLoginRequest(GpConnection **connection, GpLogin *login);
int Gpi_AppendNewUserRequest(GpConnection **connection, GpLogin *login);
int Gpi_HandleLoginReply(GpConnection **connection, GpOperation *operation, char *line);

int Gpi_AddOperation(GpConnection **connection, int type, void *data, GpOperation **out, int wait,
                     GpCallbackFunction callback, void *user);
int Gpi_FindOperation(GpConnection **connection, GpOperation **out, int key);
void Gpi_RemoveOperation(GpConnection **connection, GpOperation *operation);
void Gpi_FreeOperation(GpConnection **connection, GpOperation *operation);
int Gpi_QueueOperationResult(GpConnection **connection, GpOperation *operation);
int Gpi_DispatchOperationReply(GpConnection **connection, GpOperation *operation, char *line);
int Gpi_HandleNewProfileReply(GpConnection **connection, GpOperation *operation, char *line);
int Gpi_HandleProfileReply(GpConnection **connection, GpOperation *operation, char *line);
int Gpi_HandleRnReply(GpConnection **connection, GpOperation *operation, char *line);
int Gpi_DispatchCallbacks(GpConnection **connection, int operationId);
int Gpi_ProcessSearches(GpConnection **connection);
/* 1: there is an operation with `wait` set that is not a search. */
int Gpi_HasBlockingOperation(GpConnection **connection);

int Gpi_InitProfileTable(GpConnection **connection);
int Gpi_FindProfile(GpConnection **connection, int profileId, GpProfile **out);
void *Gpi_GetOrCreateProfile(GpConnection **connection, int profileId);
int Gpi_RemoveProfile(GpConnection **connection, GpProfile *profile);
void Gpi_RemoveProfileById(GpConnection **connection, int profileId);
int Gpi_IsProfileUnused(GpProfile *profile);
/* Keeps a copy of `info` in the profile, if profiles are kept; 0 if there is no memory for it. */
int Gpi_StoreProfileInfo(GpConnection **connection, GpProfile *profile, GpProfileInfo *info);
void Gpi_FreeProfileInfo(GpProfile *profile);
HashTable *GsHash_CreateTableDefault(int size, int buckets, HashFunction hash,
                                      CompareFunction compare, void (*release)(void *));
int Gpi_HashProfileId(void *item, int size);
int Gpi_CompareProfileIds(void *left, void *right);
void Gpi_FreeProfileFields(void *item);     /* all that the profile holds */
/* What Gpi_VisitProfiles calls with each profile and its own `arg`; 0 ends the visit. */
typedef int (*GpProfileVisitor)(GpConnection **connection, GpProfile *profile, void *arg);
/* Calls `visit` for every profile until it returns 0; returns 1 if none did. */
int Gpi_VisitProfiles(GpConnection **connection, GpProfileVisitor visit, void *arg);
/* The visitor and its other arguments, on the way through the profile table. */
typedef struct {
    GpConnection **connection;
    GpProfileVisitor visit;
    void *arg;
} GpProfileVisit;
int Gpi_CallProfileCallback(void *profile, void *visit);
GpProfile *Gpi_FindBuddyByIndex(GpConnection **connection, int index);
int Gpi_MatchBuddyIndex(GpConnection **connection, GpProfile *profile, void *arg);
int Gpi_FindProfileByNickEmail(GpConnection **connection, char *nick, char *email, GpProfile **out);
void Gpi_CopyProfileInfo(GpProfileInfo *info, GpProfileReply *reply);
int Gpi_RequestProfileInfo(GpConnection **connection, int profileId, int useStored, int wait,
                           GpCallbackFunction callback, void *user);
int Gpi_AppendProfileRequest(GpConnection **connection, int profileId, int operationId);
int Gpi_SetProfileNumericField(GpConnection **connection, int field, int value);
int Gpi_AppendUserUpdateField(GpConnection **connection, char *key, char *value);
int Gpi_AppendProfileUpdateField(GpConnection **connection, char *key, char *value);
int Gpi_FlushProfileUpdates(GpConnection **connection, GpBuffer *buffer);

int Gpi_HandleBuddyMessage(GpConnection **connection, char *line);
int Gpi_RouteBuddyMessage(GpConnection **connection, int profileId, int type, char *text);
int Gpi_AppendBuddyMessage(GpConnection **connection, int profileId, int type, char *text);
int Gpi_AppendBuddyAuthorisation(GpConnection **connection, GpProfile *profile);

/* What Gpi_ExchangePeerMessages does with the buffers of a peer. ReadPeerFrame gives the next
 * complete message in `out`, or null. */
int Gpi_CompactInputBuffer(GpConnection **connection, GpBuffer *buffer);
int Gpi_ReadPeerFrame(GpConnection **connection, GpBuffer *buffer, char **out, int *type,
                      int *length);
int Gpi_FlushPeerQueue(GpConnection **connection, GpPeer *peer);

GpPeer *Gpi_CreatePeer(GpConnection **connection, int profileId, int isOutgoing);
GpPeer *Gpi_FindConnectedPeer(GpConnection **connection, int profileId);
int Gpi_ConnectPeer(GpConnection **connection, GpPeer *peer);
int Gpi_RequestPeerProfile(GpConnection **connection, GpPeer *peer);
int Gpi_UpdatePeers(GpConnection **connection);
int Gpi_StepPeer(GpConnection **connection, GpPeer *peer);
int Gpi_UpdatePeerConnection(GpConnection **connection, GpPeer *peer);  /* one we started */
int Gpi_HandlePeerAuth(GpConnection **connection, GpPeer *peer);        /* one of the other side */
int Gpi_ExchangePeerMessages(GpConnection **connection, GpPeer *peer);
void Gpi_RemovePeer(GpConnection **connection, GpPeer *peer);
void Gpi_FreePeer(GpConnection **connection, GpPeer *peer);
int Gpi_QueuePeerMessage(GpConnection **connection, GpPeer *peer, int type, const char *text);
int Gpi_SendPeerString(GpConnection **connection, GpPeer *peer, const char *text);
int Gpi_SendPeerBytes(GpConnection **connection, GpPeer *peer, const char *data, int size);
int Gpi_SendPeerChar(GpConnection **connection, GpPeer *peer, int letter);
/* A message about a transfer: Gpi_SendTransferHeader, the keys, then the payload, which
 * Gpi_SendPeerPayload sends with its length. */
int Gpi_SendPeerPayload(GpConnection **connection, GpPeer *peer, const char *payload, int length);
int Gpi_SendTransferHeader(GpConnection **connection, GpPeer *peer, int type,
                           GpTransferId *transferId);
int Gpi_SendTransferResult(GpConnection **connection, GpTransferId *transferId, GpPeer *peer,
                           int result, const char *text);
int Gpi_HandleTransferHeader(GpConnection **connection, GpPeer *peer, int type, char *headers,
                             char *text, int length);

int Gpi_StartProfileSearch(GpConnection **connection, char *nick, char *uniqueNick, char *email,
                           char *firstName, char *lastName, int icquin, int skip, int wait,
                           GpCallbackFunction callback, void *user);
int Gpi_AllocateSearchData(GpConnection **connection, GpSearch **out, int type);
int Gpi_StartSearchOperation(GpConnection **connection, GpSearch *search, int wait,
                             GpCallbackFunction callback, void *user);
int Gpi_ConnectSearchServer(GpConnection **connection, GpOperation *operation);

#endif /* GAME_BUDDY_SERVICE_H_ */
