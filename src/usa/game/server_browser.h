/* game/server_browser.h: the browser of online game servers (GsBrowser_), made of a server list
 * (GsServerList_), the queries to the servers (GsQuery_) and a record for each server (GsServer_).
 * At the end: what a few socket library (SOCL) files share.
 *
 * The list asks a list server, over a stream socket, for the servers of a game. Each entry of the
 * reply becomes a GsServer. The query engine then asks servers for their keys in datagrams, a
 * limited number at a time. A server keeps what it is told as pairs of texts. Equal texts are
 * stored once; the comparison ignores case, so the spelling can be that of another server.
 *
 * Names come from what the code does and from the texts of the assertions. (guess) marks a name
 * that has only a hint behind it. The addresses and ports kept in the structures are in network
 * byte order. */
#ifndef GAME_SERVER_BROWSER_H_
#define GAME_SERVER_BROWSER_H_

#include "../game/buddy_service.h" /* DArray, HashTable, GsMem_, Assert_Fail */

typedef struct GsServer GsServer;
typedef struct GsServerList GsServerList;
typedef struct GsQueryEngine GsQueryEngine;
typedef struct GsBrowser GsBrowser;

/* ---- Values ---- */

/* What the functions of the list return. */
enum {
    GS_LIST_OK = 0,
    GS_LIST_SOCKET_ERROR = 1,           /* no socket */
    GS_LIST_LOOKUP_ERROR = 2,           /* the host name is not found */
    GS_LIST_CONNECTION_ERROR = 3,
    GS_LIST_DATA_ERROR = 4,             /* data that cannot be read */
    GS_LIST_MEMORY_ERROR = 5,
    GS_LIST_TOO_LONG = 6                /* a text of the request */
};

/* GsServerList.state */
enum {
    GS_LIST_LOCAL = 0,                  /* collects datagrams for 2 seconds; nothing seen sets it */
    GS_LIST_DISCONNECTED = 1,
    GS_LIST_CONNECTED = 2,              /* the reply to the request is read; updates arrive */
    GS_LIST_RECEIVING = 3               /* the request is sent, the list arrives */
};

/* GsServerList.listStep: how far the reply to the request is read. */
enum {
    GS_STEP_CRYPT_HEADER,
    GS_STEP_ADDRESS,                    /* our public address and the default port */
    GS_STEP_KEYS,
    GS_STEP_POPULAR_VALUES,
    GS_STEP_SERVERS,
    GS_STEP_DONE
};

/* The `options` of a list request. */
#define GS_OPTION_NO_SERVERS 0x2        /* connect only */
#define GS_OPTION_UNK8 0x8              /* GsServerList.unk4a4 follows */
#define GS_OPTION_LIMIT 0x80            /* a largest number of servers follows */

/* GsListKey.type */
enum { GS_KEY_STRING = 0, GS_KEY_BYTE = 1, GS_KEY_SHORT = 2 };

/* The first byte of a server's entry in the list, kept in GsServer.listFlags. */
#define GS_ENTRY_QUERYABLE 0x01         /* without it the server is not queried (guess) */
#define GS_ENTRY_PRIVATE_ADDRESS 0x02
#define GS_ENTRY_UNK10 0x08             /* GsServer.unk10 follows */
#define GS_ENTRY_PORT 0x10              /* without it the default port */
#define GS_ENTRY_PRIVATE_PORT 0x20
#define GS_ENTRY_KEYS 0x40              /* the values of the list's keys follow */
#define GS_ENTRY_PAIRS 0x80             /* pairs of name and value follow */

/* GsServer.state. A query is basic (some keys) or full. */
#define GS_SERVER_HAS_BASIC 0x01
#define GS_SERVER_HAS_FULL 0x02
#define GS_SERVER_BASIC_PENDING 0x04
#define GS_SERVER_FULL_PENDING 0x08
#define GS_SERVER_UNK20 0x20            /* tested, never set here: no query is sent */
#define GS_SERVER_REPLIED 0x40

/* The `mode` of GsQuery_ScheduleQuery. */
enum { GS_QUERY_BASIC, GS_QUERY_FULL, GS_QUERY_NONE };

/* What the list tells its callback. */
enum {
    GS_LIST_EVENT_ADDED,
    GS_LIST_EVENT_UPDATED,
    GS_LIST_EVENT_REMOVED,
    GS_LIST_EVENT_COMPLETE,             /* the end of the requested list is read, or the
                                         * time of GS_LIST_LOCAL is over */
    GS_LIST_EVENT_DISCONNECTED,         /* after an error */
    GS_LIST_EVENT_ERROR,                /* GsServerList.lastError has the text */
    GS_LIST_EVENT_PUBLIC_ADDRESS
};

/* What the query engine tells its callback. */
enum { GS_QUERY_EVENT_REPLY, GS_QUERY_EVENT_FAILED, GS_QUERY_EVENT_IDLE };

/* What the browser tells the game's callback. */
enum {
    GS_BROWSER_SERVER_ADDED,
    GS_BROWSER_SERVER_UPDATED,
    GS_BROWSER_UPDATE_FAILED,
    GS_BROWSER_SERVER_REMOVED,
    GS_BROWSER_COMPLETE,
    GS_BROWSER_ERROR
};

/* The `mode` of GsServerList_SortServers: how the values of the key are compared. */
enum { GS_SORT_INT, GS_SORT_NUMBER, GS_SORT_TEXT, GS_SORT_TEXT_IGNORE_CASE };

#define GS_MAX_REQUESTED_KEYS 20
#define GS_MAX_POPULAR_VALUES 255
#define GS_IN_BUFFER_SIZE 0x1000

/* ---- Structures ---- */

typedef struct {
    unsigned char len;
    unsigned char family;               /* 2: IPv4 */
    unsigned short port;
    unsigned int address;
} GsSockAddr;                           /* 8 bytes */

/* An item of the table of all texts. */
typedef struct {
    char *text;
    int refCount;
} GsSharedString;                       /* 8 bytes */

/* An item of GsServer.keys; both are shared texts. */
typedef struct {
    char *name;
    char *value;
} GsServerKey;                          /* 8 bytes */

/* An item of GsServerList.keys: a key whose value the entries with GS_ENTRY_KEYS
 * carry. */
typedef struct {
    char *name;                         /* a shared text */
    int type;                           /* GS_KEY_... */
} GsListKey;                            /* 8 bytes */

struct GsServer {
    unsigned int address;
    unsigned short port;
    unsigned int privateAddress;        /* 0x08 */
    unsigned short privatePort;
    unsigned int unk10;                 /* an address, matched in replies on the engine's socket
                                         * unk24 */
    unsigned char state;                /* 0x14: GS_SERVER_... */
    unsigned char listFlags;            /* 0x15: GS_ENTRY_... */
    HashTable *keys;                    /* 0x18: of GsServerKey */
    unsigned int ping;                  /* 0x1c: milliseconds; the send time while a query runs */
    GsServer *next;                     /* 0x20: in a queue, or in the list of removed servers */
};                                      /* 0x24 bytes */

typedef struct GsServerQueue {
    GsServer *head;
    GsServer *tail;
    int count;
} GsServerQueue;                        /* 0x0c bytes */

typedef void (*GsListCallback)(GsServerList *list, int event, GsServer *server, void *arg);
typedef void (*GsQueryCallback)(GsQueryEngine *engine, int event, GsServer *server, void *arg);
typedef void (*GsBrowserCallback)(GsBrowser *browser, int event, GsServer *server, void *arg);

struct GsQueryEngine {
    int protocol;                       /* 1: binary queries (fe fd), else text ones */
    int maxQueries;                     /* at the same time */
    GsServerQueue active;               /* 0x08: servers being asked; none is sent to a server
                                         * with GS_SERVER_UNK20 */
    GsServerQueue pending;              /* 0x14: queries waiting */
    int socket;                         /* 0x20: datagrams */
    int unk24;                          /* the other socket of GsQuery_ReceiveReplies */
    unsigned int publicAddress;         /* 0x28: ours; a server with the same one that has a
                                         * private address is asked there */
    unsigned char requestedKeys[GS_MAX_REQUESTED_KEYS];    /* 0x2c: indexes of gGsKeyNames */
    int numRequestedKeys;               /* 0x40 */
    GsQueryCallback callback;           /* 0x44 */
    void *arg;                          /* 0x48 */
};                                      /* 0x4c bytes */

/* The state of the cipher of the list's replies. */
typedef struct {
    unsigned char table[0x100];
    unsigned char unk100[5];            /* indexes and last bytes, changed by every byte */
} GsCipher;                             /* 0x105 bytes */

struct GsServerList {
    int state;                          /* GS_LIST_... */
    DArray *servers;                    /* of GsServer * */
    DArray *keys;                       /* 0x08: of GsListKey */
    char gameName[0x24];                /* 0x0c: the game asked about; also picks the list server */
    char fromName[0x24];                /* 0x30: the game that asks */
    char secretKey[0x20];               /* 0x54 */
    char challenge[8];                  /* 0x74: random, sent with a request */
    unsigned char *inBuffer;            /* 0x7c: GS_IN_BUFFER_SIZE bytes */
    int inBufferLength;                 /* 0x80 */
    char *popularValues[GS_MAX_POPULAR_VALUES];    /* 0x84: entries name them by index */
    int numPopularValues;               /* 0x480 */
    int expectedCount;                  /* 0x484: of the keys or values being read; -1: not yet */
    GsListCallback callback;            /* 0x488 */
    /* 0x48c: for messages of type 5 about a server */
    void (*message5Callback)(GsServerList *list, GsServer *server, unsigned int value, int count,
                             unsigned char **texts, void *arg);
    /* 0x490: for the items of messages of type 6. If the message's first byte is not 0, one more
     * call follows the last item, with zeros between list and arg. */
    void (*message6Callback)(GsServerList *list, unsigned char *name, unsigned int address,
                             unsigned short port, unsigned int value, unsigned char *text,
                             void *arg);
    void *arg;                          /* 0x494: for the three callbacks */
    char *sortKey;                      /* 0x498 */
    int ascending;                      /* 0x49c */
    unsigned int publicAddress;         /* 0x4a0: ours, as the list server sees it */
    unsigned int unk4a4;                /* see GS_OPTION_UNK8 */
    unsigned short defaultPort;         /* 0x4a8: 0xffff: the reply is an error text */
    char *lastError;                    /* 0x4ac */
    int socket;                         /* 0x4b0: -1: none */
    int localStartTime;                 /* 0x4b4: of GS_LIST_LOCAL, in milliseconds */
    int version;                        /* 0x4b8: given to GsServerList_InitList, sent in a request */
    GsCipher cipher;                    /* 0x4bc */
    unsigned int options;               /* 0x5c4: GS_OPTION_..., of the last request */
    int listStep;                       /* 0x5c8: GS_STEP_... */
    int unk5cc;                         /* set to 0 */
    GsServer *removedServers;           /* 0x5d0: for GsServerList_FreeRemovedServers */
};                                      /* 0x5d4 bytes */

struct GsBrowser {
    GsQueryEngine engine;
    GsServerList list;                  /* 0x4c */
    int disconnectOnComplete;           /* 0x620 */
    int noQueries;                      /* 0x624: new servers are not queried */
    unsigned int awaitedAddress;        /* 0x628: cleared when the server with this address and */
    unsigned short awaitedPort;         /* port is reported; nothing seen sets them (guess) */
    GsBrowserCallback callback;         /* 0x630 */
    void *arg;                          /* 0x634 */
};                                      /* 0x638 bytes */

/* ---- Data ---- */

extern const char *gGsKeyNames[];     /* the names of the keys, by number */
extern char gGsServerListFileName[];            /* "sb_serverlist.c" */
extern char gGsServerEmptyString[];            /* "" */
extern int gGsServiceStatus;               /* 1: the online services are available */
extern GsServer *gGsNoServer;         /* never written: no server */
extern GsServerList *gGsServerListBeingSorted;     /* the list being sorted */

/* ---- Functions ---- */

GsBrowser *GsBrowser_CreateBrowser(const char *gameName, const char *fromName,
                                   const char *secretKey, int version, int maxQueries,
                                   int protocol, int ignoreAvailability,
                                   GsBrowserCallback callback, void *arg);
int GsBrowser_RequestServerList(GsBrowser *browser, int async, int disconnectOnComplete,
                                unsigned char *keys, int numKeys, const char *filter,
                                int options, int maxServers);
int GsBrowser_UpdateBrowser(GsBrowser *browser);
void GsBrowser_StopQueries(GsBrowser *browser);
int GsBrowser_GetServerCount(GsBrowser *browser);
GsServer *GsBrowser_GetServer(GsBrowser *browser, int index);
void GsBrowser_SortServers(GsBrowser *browser, int ascending, char *sortKey, int mode);
void GsBrowser_HandleListEvent(GsServerList *list, int event, GsServer *server, void *arg);

void GsServerList_InitList(GsServerList *list, const char *gameName, const char *fromName,
                   const char *secretKey, int version, int ignoreAvailability,
                   GsListCallback callback, void *arg);
int GsServerList_ConnectToListServer(GsServerList *list);
int GsServerList_SendListRequest(GsServerList *list, char *keys, char *filter,
                                 unsigned int options, int maxServers);
int GsServerList_SendWithReconnect(GsServerList *list, void *data, int len);
void GsServerList_Disconnect(GsServerList *list);
void GsServerList_NotifyAndDisconnect(GsServerList *list);
void GsServerList_GenerateRequestKey(GsServerList *list);
void GsServerList_AppendByte(unsigned char **cursor, int value, int *length);
void GsServerList_AppendWord(unsigned char **cursor, int value, int *length);
void GsServerList_AppendString(char **cursor, char *text, int *length);
void GsServerList_AppendBytes(unsigned char **cursor, const void *data, int size, int *length);
int GsServerList_SendDirectedMessage(GsServerList *list, unsigned int address,
                                     unsigned short port, void *data, int len);
int GsServerList_ReceiveDatagrams(GsServerList *list);
int GsServerList_ReadListStream(GsServerList *list);
int GsServerList_UpdateList(GsServerList *list);    /* one step, by GsServerList.state */
int GsServerList_ReplaceKeyTable(GsServerList *list, unsigned char *data, int len);
int GsServerList_RemoveEndpoint(GsServerList *list, unsigned char *data, int len);
int GsServerList_ParseInitialList(GsServerList *list);
int GsServerList_UpdateList(GsServerList *list);
int GsServerList_ReadListStream(GsServerList *list);
int GsServerList_ProcessListUpdates(GsServerList *list);    /* the messages after the first list */
int GsServerList_UpdateServer(GsServerList *list, unsigned char *data, int len);
int GsServerList_HandleEndpointMessage(GsServerList *list, unsigned char *data, int len);
int GsServerList_ReadNamedEndpoints(GsServerList *list, unsigned char *data, int len);
int GsServerList_ReadAndAddServer(GsServerList *list, unsigned char *data, int len);
int GsServerList_DecodeServerFields(GsServerList *list, GsServer *server, unsigned char *data, int len, int indexed);
void GsServerList_SetLastError(GsServerList *list, char *lastError);
int GsServerList_CStringSize(signed char *text, int len);
/* The size of an entry's fixed part, from its first byte. */
int GsServerList_GetEndpointSize(int listFlags);
/* 1: the values of the list's keys, or the pairs of name and value, are all there. */
int GsServerList_CheckIndexedFields(GsServerList *list, unsigned char *data, int len);
int GsServerList_CheckStringPairs(signed char *data, int len);
/* The address and port of an entry. */
void GsServerList_ReadAddress(GsServerList *list, unsigned char *data, int len, void *address,
                   unsigned short *port);
/* Makes the cipher's key from the reply's bytes, the secret key and the challenge. */
void GsServerList_InitCipher(GsServerList *list, signed char *data, int len);
void GsServerList_DecryptBuffer(void *cipher, unsigned char *data, int len);    /* decrypts */
void GsServerList_FreeKeyTable(GsServerList *list);
void GsServerList_ReleaseSharedValues(GsServerList *list);
char *GsServerList_InternString(GsServerList *list, char *text);
void GsServerList_ReleaseString(GsServerList *list, char *text);
void GsServerList_InitServerArray(GsServerList *list);
int GsServerList_GetServerCount(GsServerList *list);
GsServer *GsServerList_GetServer(GsServerList *list, int index);
void GsServerList_AddServer(GsServerList *list, GsServer *server);
void GsServerList_RemoveServerAt(GsServerList *list, int index);
void GsServerList_ClearServers(GsServerList *list);
void GsServerList_QueueRemovedServer(GsServerList *list, GsServer *server);
void GsServerList_FreeRemovedServers(GsServerList *list);
int GsServerList_FindEndpoint(GsServerList *list, int address, int port);
void GsServerList_SortServers(GsServerList *list, int ascending, char *sortKey, int mode);
/* Comparisons for DArray_SortItems; a and b are the addresses of two items of `servers`. */
int GsServerList_CompareIntFields(void *a, void *b);
int GsServerList_CompareNumericFields(GsServer **a, GsServer **b);
int GsServerList_CompareTextFields(GsServer **a, GsServer **b);
int GsServerList_CompareTextKeys(GsServer **a, GsServer **b);

void GsQuery_InitQueries(GsQueryEngine *engine, int maxQueries, int protocol,
                         int ignoreAvailability, GsQueryCallback callback, void *arg);
void GsQuery_InitQueue(GsServerQueue *queue);
void GsQuery_ResetQueues(GsQueryEngine *engine);
void GsQuery_CloseQueries(GsQueryEngine *engine);
void GsQuery_ScheduleQuery(GsQueryEngine *engine, GsServer *server, int front, int mode);
void GsQuery_SetPublicAddress(GsQueryEngine *engine, unsigned int publicAddress);
void GsQuery_QueueAndMaybeSendQuery(GsQueryEngine *engine, GsServer *server);
void GsQuery_CancelServerQuery(GsQueryEngine *engine, GsServer *server);
void GsQuery_AppendServer(GsServerQueue *queue, GsServer *server);
void GsQuery_PrependServer(GsServerQueue *queue, GsServer *server);
void GsQuery_AddRequestedKey(GsQueryEngine *engine, unsigned char key);

GsServer *GsServer_CreateRecord(GsServerList *list, int address, unsigned short port);
void GsServer_FreeRecord(GsServer **item);
int GsServer_IsNull(GsServer *server);    /* 1: it is gGsNoServer */
unsigned char GsServer_GetDataFlags(GsServer *server);                     /* GsServer.state */
void func_02068430(GsServer *server, unsigned char state);
void func_02068438(GsServer *server, int unk10);
void GsServer_SetPrivateAddress(GsServer *server, int privateAddress, unsigned short privatePort);
void func_0206844c(GsServer *server, unsigned char listFlags);
int GsServer_GetAddress(GsServer *server);
unsigned short GsServer_GetNetworkPort(GsServer *server);
int GsServer_GetPing(GsServer *server);
GsServer *GsServer_GetNext(GsServer *server);
void GsServer_SetNext(GsServer *server, GsServer *next);
int GsServer_GetPrivateAddress(GsServer *server);    /* GsServer.privateAddress */
unsigned short GsServer_GetPrivatePort(GsServer *server);   /* in host byte order */
int GsServer_HasPrivateAddress(GsServer *server);
unsigned short GsServer_GetPort(GsServer *server);          /* in host byte order */
const char *GsServer_GetStringField(GsServer *server, const char *name, const char *fallback);
int GsServer_GetIntField(GsServer *server, const unsigned char *name, int fallback);
double GsServer_GetNumericField(GsServer *server, const char *name, double fallback);
void GsServer_SetStringField(GsServer *server, char *name, char *value);
void GsServer_SetIntField(GsServer *server, char *name, int value);
HashTable *GsServer_GetStringTable(GsServerList *list);            /* of GsSharedString */
/* The functions of the table of GsSharedString, and of GsServer.keys. */
int GsServer_HashSharedString(void *item, int bucketCount);
int GsServer_CompareSharedStrings(void *a, void *b);
void GsServer_FreeSharedString(void *item);
int GsServer_HashKey(void *item, int bucketCount);
int GsServer_CompareKeys(void *a, void *b);
void GsServer_ReleaseStringPair(void *item);
HashTable *GsHash_CreateTable(int elemSize, int bucketCount, int capacity, HashFunction hash,
                              CompareFunction compare, void (*disposeItem)(void *item));
int Gs_HashStringIgnoreCase(const signed char *text, unsigned int bucketCount);   /* its bucket */
int GsBrowser_GetAddressForComparison(GsBrowser *browser);  /* GsServerList.publicAddress */

/* ---- The socket wrappers, as they are defined ---- */

int Gs_OpenSocket(int family, int type, int protocol);
int Gs_ConnectSocket(int sock, GsSockAddr *address, unsigned char len);
int Gs_IsSocketReadable(int sock);
int Gs_SendBuffer(int sock, const void *data, int len, int flags);
int Gs_ReceiveBuffer(int sock, void *buffer, int size, int flags);
int Gs_SendDatagram(int sock, const void *data, int len, int flags, const GsSockAddr *to,
                    int toLen);
int Gs_ReceiveDatagram(int sock, void *buffer, int size, int flags, unsigned char *from,
                       int *fromLen);
int Gs_GetMilliseconds(void);

#endif /* GAME_SERVER_BROWSER_H_ */
