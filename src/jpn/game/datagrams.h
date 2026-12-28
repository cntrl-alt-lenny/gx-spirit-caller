/* game/datagrams.h: the parts of online play that send single datagrams.
 *
 *   Gt2_       connections between two consoles, with messages that are sent again until the other
 *              side has acknowledged them
 *   GsNat_     NAT negotiation: finds the address at which another console can be reached
 *   GsReport_  this console's entry on the server list, and the answers to questions about it
 *   GsQuery_   questions to the servers that were found
 *   GsData_    requests to the data server (its replies are texts of the form \key\value\...)
 *
 * Names come from the texts of the assertions, the keys of the protocols and the use in the code.
 * (guess) marks a name that has only the use of the member behind it. */
#ifndef GAME_DATAGRAMS_H_
#define GAME_DATAGRAMS_H_

#include "buddy_service.h"

/* ---- Addresses ---- */

/* The bytes of a number the other way round: from or to network byte order. */
#define SWAP_BYTES_16(value) ((((value) >> 8) & 0xff) | (((value) << 8) & 0xff00))
#define SWAP_BYTES_32(value) \
    ((((value) >> 24) & 0xff) | (((value) >> 8) & 0xff00) | (((value) << 8) & 0xff0000) | \
     (((value) << 24) & 0xff000000))

enum { ADDRESS_FAMILY_IPV4 = 2, SOCKET_TYPE_DATAGRAM = 2 };

typedef struct SocketAddress {
    unsigned char length;
    unsigned char family;               /* ADDRESS_FAMILY_IPV4 */
    unsigned short port;                /* in network byte order */
    unsigned int address;               /* the same */
} SocketAddress;                       /* 8 bytes */

/* What SOC_GetHostByName returns. */
typedef struct {
    char *name;
    char **aliases;
    unsigned short addressType;
    unsigned short addressLength;
    unsigned int **addresses;           /* 0x0c: ends with a null */
} HostEntry;

/* ---- Gt2: connections between consoles ---- */

typedef struct Gt2Connection Gt2Connection;
typedef struct Gt2Socket Gt2Socket;

/* What the functions return and Gt2Connection.connectResult holds. */
enum {
    GT2_SUCCESS = 0,
    GT2_OUT_OF_MEMORY = 1,
    GT2_REJECTED = 2,                   /* also: the other side closed it before it was open */
    GT2_NETWORK_ERROR = 3,
    GT2_BAD_ADDRESS = 4,
    GT2_DUPLICATE_ADDRESS = 5,          /* there is a connection to this address already */
    GT2_TIMED_OUT = 6,
    GT2_PROTOCOL_ERROR = 7
};

/* Why a connection was closed (Gt2Callbacks.closed). */
enum {
    GT2_CLOSED_HERE = 0,
    GT2_CLOSED_THERE = 1,
    GT2_CLOSED_PROTOCOL_ERROR = 2,
    GT2_CLOSED_OUT_OF_MEMORY = 4
};

/* Gt2Connection.state. The side that connects goes 0, 1, 5; the other 2, 3, 4, 5. */
enum {
    GT2_STATE_SENT_CHALLENGE = 0,       /* also before the challenge is sent */
    GT2_STATE_SENT_RESPONSE = 1,        /* waits to be accepted or rejected */
    GT2_STATE_WAIT_CHALLENGE = 2,
    GT2_STATE_WAIT_RESPONSE = 3,
    GT2_STATE_WAIT_DECISION = 4,        /* the game must accept or reject it */
    GT2_STATE_CONNECTED = 5,
    GT2_STATE_CLOSING = 6,              /* closed here, the other side has not confirmed it */
    GT2_STATE_CLOSED = 7
};

/* Types of message. The first ones are reliable: they have the header described at
 * GT2_HEADER_SIZE, are kept until acknowledged and are handled in order. */
enum {
    GT2_MESSAGE_DATA = 0,
    GT2_MESSAGE_CHALLENGE = 1,          /* a challenge */
    GT2_MESSAGE_CHALLENGE_REPLY = 2,    /* the response to it, and a challenge */
    GT2_MESSAGE_RESPONSE = 3,           /* the response to that, and the game's first message */
    GT2_MESSAGE_ACCEPT = 4,
    GT2_MESSAGE_REJECT = 5,             /* with the game's message */
    GT2_MESSAGE_CLOSE = 6,
    GT2_MESSAGE_KEEP_ALIVE = 7,         /* nothing is done with it beyond the acknowledgement */

    GT2_MESSAGE_ACK = 100,
    GT2_MESSAGE_RESEND = 101,           /* asks for missing messages */
    GT2_MESSAGE_PING = 102,
    GT2_MESSAGE_PONG = 103,
    GT2_MESSAGE_CLOSED = 104            /* the connection does not exist any more */
};

/* The header of a reliable message: the 2 bytes at gGt2MessageMagic, the type, the number of this
 * message, and the number expected next from the other side; the numbers with the high byte
 * first. */
#define GT2_HEADER_SIZE 7
#define GT2_CHALLENGE_SIZE 32           /* a challenge, and the response to one */

#define GT2_KEEP_ALIVE_MSEC 30000
#define GT2_ACK_DELAY_MSEC 100
#define GT2_DEFAULT_BUFFER_SIZE 0x10000

typedef struct Gt2Buffer {
    char *data;
    int size;
    int len;                            /* bytes in use */
} Gt2Buffer;                            /* 0x0c bytes */

/* A message in Gt2Connection.sendBuffer that is not acknowledged yet. */
typedef struct {
    int offset;                         /* in the buffer; the header is included */
    int size;
    unsigned short sequence;
    int sentTime;                       /* 0x0c: in ms */
} Gt2SentMessage;                       /* 0x10 bytes */

/* A message in Gt2Connection.receiveBuffer that arrived before one with a lower number. */
typedef struct {
    int offset;                         /* in the buffer; without the header */
    int size;
    int type;                           /* GT2_MESSAGE_... */
    unsigned short sequence;            /* 0x0c */
} Gt2EarlyMessage;                      /* 0x10 bytes */

/* The game's functions for one connection; each may be null. Messages of size 0 come as null. */
typedef struct {
    void (*connected)(Gt2Connection *connection, int result, void *message, int size);
    void (*received)(Gt2Connection *connection, void *message, int size, int isReliable);
    void (*closed)(Gt2Connection *connection, int reason);
    void (*pinged)(Gt2Connection *connection, int latency);     /* there and back, in ms */
} Gt2Callbacks;                         /* 0x10 bytes */

/* An item of Gt2Connection.sendFilters and receiveFilters: gets the message in place of the other
 * side or the game. `index` is its place in the array. (guess) */
typedef void (*Gt2Filter)(Gt2Connection *connection, int index, void *message, int size,
                          int isReliable);

struct Gt2Connection {
    int address;                        /* of the other side; with `port` the key in the table */
    unsigned short port;                /* 0x04: in host byte order */
    Gt2Socket *socket;                  /* 0x08 */
    int state;                          /* 0x0c: GT2_STATE_... */
    int isOutgoing;                     /* 0x10: 1: started here, 0: by the other side */
    int isDecisionPending;              /* 0x14: closed before the game accepted or rejected it;
                                         * it is not freed until the game does */
    int connectResult;                  /* 0x18: GT2_... */
    int startTime;                      /* 0x1c: in ms */
    int connectTimeout;                 /* 0x20: in ms, 0 for none; for outgoing ones */
    int useCount;                       /* 0x24: callbacks running, or a caller that waits for the
                                         * connection; not freed while above 0 */
    Gt2Callbacks callbacks;             /* 0x28 */
    void *firstMessage;                 /* 0x38: sent with the response, then freed */
    int firstMessageSize;               /* 0x3c */
    void *userData;                     /* 0x40: the game's own */
    Gt2Buffer receiveBuffer;            /* 0x44 */
    Gt2Buffer sendBuffer;               /* 0x50 */
    DArray *earlyMessages;              /* 0x5c: of Gt2EarlyMessage, by sequence */
    DArray *sentMessages;               /* 0x60: of Gt2SentMessage */
    unsigned short sendSequence;        /* 0x64: of the next reliable message sent */
    unsigned short receiveSequence;     /* 0x66: of the next one to handle */
    char expectedResponse[GT2_CHALLENGE_SIZE];  /* 0x68: to the challenge sent */
    int lastSendTime;                   /* 0x88: of the last attempt to send, in ms */
    int challengeTime;                  /* 0x8c: when the challenge reply was sent, in ms */
    int isAckPending;                   /* 0x90 */
    int ackRequestTime;                 /* 0x94: when isAckPending was set, in ms */
    DArray *sendFilters;                /* 0x98: of Gt2Filter */
    DArray *receiveFilters;             /* 0x9c: of Gt2Filter */
};                                      /* 0xa0 bytes */

/* A console wants to connect. `latency` is the time its response took, in ms. */
typedef void (*Gt2ConnectAttemptCallback)(Gt2Socket *socket, Gt2Connection *connection,
                                          int address, int port, int latency, void *message,
                                          int size);
/* A datagram from an address without a connection. Not 0: it was for the game. */
typedef int (*Gt2UnknownPeerCallback)(Gt2Socket *socket, int address, int port, void *data,
                                      int size);
typedef void (*Gt2SocketErrorCallback)(Gt2Socket *socket);
/* Sees every datagram. `connection` is null for an unknown address; isReset: an error that closes
 * the connection, without data (guess). */
typedef void (*Gt2DatagramCallback)(Gt2Socket *socket, Gt2Connection *connection, int address,
                                    int port, int isReset, void *data, int size);

struct Gt2Socket {
    int handle;                        /* -1: none */
    int address;                        /* its own */
    unsigned short port;                /* 0x08: in host byte order */
    HashTable *connections;             /* 0x0c: of Gt2Connection *, by address and port */
    DArray *closedConnections;          /* 0x10: of Gt2Connection *, to be freed */
    int isFreePending;                  /* 0x14: free it when the last callback has returned */
    int hasFailed;                      /* 0x18 */
    int useCount;                       /* 0x1c: callbacks running */
    Gt2ConnectAttemptCallback connectAttempt;   /* 0x20: null: nobody can connect */
    Gt2SocketErrorCallback failed;      /* 0x24 */
    Gt2DatagramCallback sentDatagram;   /* 0x28 */
    Gt2DatagramCallback receivedDatagram;       /* 0x2c */
    Gt2UnknownPeerCallback unknownPeer; /* 0x30 */
    int unk34;
    int sendBufferSize;                 /* 0x38: of each connection */
    int receiveBufferSize;              /* 0x3c */
    int unk40;
};                                      /* 0x44 bytes */

/* Many of these return 0 when the socket was freed on the way or sending failed: the caller must
 * then stop and not touch the connection again. */

int Gt2_CreateBoundSocket(Gt2Socket **out, char *endpoint, int sendBufferSize,
                          int receiveBufferSize, Gt2SocketErrorCallback failed);
int Gt2_OpenSocket(Gt2Socket **socket, char *endpoint, int sendBufferSize, int receiveBufferSize,
                   Gt2SocketErrorCallback failed);
void Gt2_FreeSocket(Gt2Socket *socket);
void Gt2_HandleSocketFailure(Gt2Socket *socket);
void Gt2_SetUnknownPeerCallback(Gt2Socket *socket, Gt2UnknownPeerCallback callback);
void Gt2_SetIncomingCallback(Gt2Socket *socket, Gt2ConnectAttemptCallback callback);
void Gt2_SetConnectionListener(Gt2Socket *socket, Gt2ConnectAttemptCallback callback);
/* "address:port", both parts optional; 0 if it cannot be read. */
int Gt2_ParseEndpoint(char *endpoint, int *addressOut, unsigned short *portOut);

/* The ports are in host byte order. */
Gt2Connection *Gt2_FindConnection(Gt2Socket *socket, int address, unsigned short port);
int Gt2_CreateConnection(Gt2Socket *socket, Gt2Connection **out, int address, unsigned short port);
int Gt2_CreateIncomingConnection(Gt2Socket *socket, Gt2Connection **out, int address,
                                 unsigned short port);
int Gt2_CreateOutgoingConnection(Gt2Socket *socket, Gt2Connection **out, int address,
                                 unsigned short port);
int Gt2_ConnectToPeer(Gt2Socket *socket, Gt2Connection **out, char *endpoint, char *message,
                      int size, int timeout, Gt2Callbacks *callbacks, int wait);
int Gt2_StartHandshake(Gt2Connection *connection, char *message, int size,
                       Gt2Callbacks *callbacks);
void Gt2_RejectConnection(Gt2Connection *connection, char *message, int size);
void Gt2_FreeConnection(Gt2Connection *connection);
/* flag 0: asks the other side to close; otherwise closes at once. */
void Gt2_CloseConnection(Gt2Connection *connection, int flag);
int Gt2_SendCloseRequest(Gt2Connection *connection);       /* sends GT2_MESSAGE_CLOSE */
void Gt2_CloseAllConnections(Gt2Socket *socket);
void Gt2_MarkConnectionClosed(Gt2Connection *connection);
int Gt2_CloseAndNotify(Gt2Connection *connection, int connectResult, int closeReason);
int Gt2_CloseOutOfMemory(Gt2Connection *connection);
int Gt2_CloseOnProtocolError(Gt2Connection *connection);
void Gt2_TryRemoveConnection(Gt2Connection *connection);  /* removes it from the socket's list or table */
void *Gt2_GetConnectionData(Gt2Connection *connection);
void Gt2_SetConnectionData(Gt2Connection *connection, void *userData);
int Gt2_HashEndpoint(void *item, int bucketCount);
int Gt2_CompareEndpoints(void *a, void *b);

/* Calling the game's functions. */
int Gt2_NotifySocketError(Gt2Socket *socket);                   /* failed */
int Gt2_NotifyConnectionAttempt(Gt2Socket *socket, Gt2Connection *connection, int address, int port,
                                int latency, void *message, int size);  /* connectAttempt */
/* unknownPeer; *isForGame gets its result, or 0 if there is no such function */
int Gt2_HandleUnknownSender(Gt2Socket *socket, int address, int port, void *data, int size,
                            int *isForGame);
/* sentDatagram if isSent is not 0, else receivedDatagram; `connection` may be null */
int Gt2_NotifyPacket(Gt2Socket *socket, Gt2Connection *connection, int address, int port,
                     int isReset, void *data, int size, int isSent);
int Gt2_NotifyConnectResult(Gt2Connection *connection, int result, void *message, int size); /* connected */
int Gt2_NotifyMessage(Gt2Connection *connection, void *message, int size, int isReliable);
int Gt2_NotifyDisconnect(Gt2Connection *connection, int reason);
int Gt2_RunSendFilter(Gt2Connection *connection, int index, void *message, int size, int isReliable);
int Gt2_RunReceiveFilter(Gt2Connection *connection, int index, void *message, int size, int isReliable);

/* Time-outs; `now` is Gs_GetMilliseconds(). */
int Gt2_UpdateConnectionTimers(Gt2Connection *connection, int now);
int Gt2_CheckConnectTimeout(Gt2Connection *connection, unsigned int now);
int Gt2_RetryTimedOutMessages(Gt2Connection *connection, unsigned int now);
int Gt2_CheckConnectionTimer30000(Gt2Connection *connection, int now);
int Gt2_CheckDelayedAck(Gt2Connection *connection, int now);
int Gt2_UpdateOneConnection(Gt2Connection **item, int *now);

/* Challenges are random texts of GT2_CHALLENGE_SIZE characters, without a final zero. */
unsigned char *Gt2_MakeChallenge(unsigned char *challenge); /* makes one */
char *Gt2_BuildAuthReply(char *response, char *challenge);   /* the response to one */

/* Buffers. */
int Gt2_GetBufferSpace(Gt2Buffer *buffer);
void Gt2_AppendByte(Gt2Buffer *buffer, int value);
void Gt2_AppendBigEndian16(Gt2Buffer *buffer, int value);
void Gt2_AppendBytes(Gt2Buffer *buffer, void *data, int size);
void Gt2_RemoveBufferRange(Gt2Buffer *buffer, int start, int size);
unsigned int Gt2_ReadBigEndian16(unsigned char *data, int offset);
int Gt2_CompareSequences(int a, int b);                 /* below 0: a comes before b */
/* A size of -1: the length of the text with its final zero. Null becomes an empty text of size 0. */
void Gt2_NormalisePayload(char **message, int *size);

/* Sending. */
int Gt2_BeginReliableMessage(Gt2Connection *connection, int type, int size, int *isClosed);
int Gt2_QueueSendRecord(Gt2Connection *connection, unsigned short sequence, int size);
int Gt2_SendLastQueuedMessage(Gt2Connection *connection);
int Gt2_SendDatagram(Gt2Socket *socket, int address, unsigned short port, char *data, int size);
int Gt2_SendToPeer(Gt2Connection *connection, void *data, int size);
int Gt2_SendUnreliableData(Gt2Connection *connection, void *data, int size);
int Gt2_ResendMessage(Gt2Connection *connection, Gt2SentMessage *message);
int Gt2_SendPayload(Gt2Connection *connection, void *message, int size, int isReliable);
void Gt2_SendMessage(Gt2Connection *connection, char *message, int size, int isReliable);
int Gt2_GetSendBufferSpace(Gt2Connection *connection);
int Gt2_SendRejection(Gt2Connection *connection, void *message, int size);
int Gt2_SendAck(Gt2Connection *connection);
/* Sends GT2_MESSAGE_PONG. */
int Gt2_SendType0x67(Gt2Connection *connection, unsigned char *packet, int size);
int Gt2_SendDisconnectNotice(Gt2Socket *socket, int address, unsigned short port);  /* ..._CLOSED */
int Gt2_SendKeepAlive(Gt2Connection *connection);           /* sends GT2_MESSAGE_KEEP_ALIVE */
int Gt2_NotifyPeerOfDisconnect(Gt2Connection *connection);           /* sends GT2_MESSAGE_CLOSED */
/* Sends GT2_MESSAGE_RESEND for the numbers `first` to `last`. */
int Gt2_RequestRetransmission(Gt2Connection *connection, int first, int last);
/* Send GT2_MESSAGE_CHALLENGE_REPLY and GT2_MESSAGE_RESPONSE. */
int Gt2_SendServerChallenge(Gt2Connection *connection, char *response, char *challenge);
int Gt2_SendType3With32BytePrefix(Gt2Connection *connection, void *response, void *message, int size);
int Gt2_SendInitialChallenge(Gt2Connection *connection, void *challenge);  /* sends GT2_MESSAGE_CHALLENGE */

/* Receiving. */
int Gt2_DispatchDatagram(Gt2Socket *socket, unsigned char *data, int size, int address,
                         unsigned short port);
int Gt2_HandleSocketErrorMinus15(Gt2Socket *socket, int address, unsigned short port);
int Gt2_HandleResendRequest(Gt2Connection *connection, unsigned char *data, int size);
int Gt2_HandlePing(Gt2Connection *connection, unsigned char *packet, int size);
int Gt2_HandleReliableMessage(Gt2Connection *connection, int type, unsigned char *data, int size);
int Gt2_DispatchOrderedMessage(Gt2Connection *connection, int type, void *data, int size);
int Gt2_BufferOutOfOrderMessage(Gt2Connection *connection, int type, int sequence, void *data,
                                int size, int *isOutOfMemory);
int Gt2_DeliverQueuedMessages(Gt2Connection *connection);
void Gt2_RemoveQueuedMessage(Gt2Connection *connection, Gt2EarlyMessage *message, int index);
/* Drops the sent messages before `nextExpected`, the number the other side waits for. */
int Gt2_DropAcknowledgedMessages(Gt2Connection *connection, int nextExpected);
void Gt2_ScheduleAck(Gt2Connection *connection);
int Gt2_CompareMessageSerials(void *a, void *b);                    /* compares two Gt2EarlyMessage */
int Gt2_DeliverReliableMessage(Gt2Connection *connection, void *message, int size);
int Gt2_DeliverUnreliableMessage(Gt2Connection *connection, void *message, int size);
int Gt2_HandleClientChallenge(Gt2Connection *connection, void *data, int size); /* GT2_MESSAGE_CHALLENGE */
int Gt2_HandleServerChallenge(Gt2Connection *connection, void *data, int size); /* ..._CHALLENGE_REPLY */
int Gt2_HandleIncomingAuth(Gt2Connection *connection, char *data, int size);
int Gt2_HandleAcceptance(Gt2Connection *connection);
int Gt2_HandleRejection(Gt2Connection *connection, void *message, int size);
int Gt2_HandleCloseRequest(Gt2Connection *connection);           /* GT2_MESSAGE_CLOSE */
int Gt2_HandleDisconnectNotice(Gt2Connection *connection);           /* GT2_MESSAGE_CLOSED */

/* ---- GsNat: NAT negotiation ---- */

/* GsNatNegotiation.state */
enum {
    NAT_STATE_REGISTERING = 0,          /* until the servers have answered */
    NAT_STATE_WAIT_PEER = 1,            /* until the server tells the other side's address */
    NAT_STATE_PINGING = 2,
    NAT_STATE_CONNECTED = 3,            /* the other side has our packets, and we have its */
    NAT_STATE_FINISHED = 4              /* removed at the next update */
};

/* GsNatPacket.type, those with a name here */
enum {
    NAT_PACKET_REGISTER = 0,
    NAT_PACKET_PEER_ADDRESS = 5,        /* from the server */
    NAT_PACKET_PING = 7                 /* from console to console */
};
#define NAT_PACKET_VERSION 2
#define NAT_PING_INTERVAL_MSEC 700
#define NAT_PING_RETRY_LIMIT 12         /* for GsNatNegotiation.retryLimit */

typedef struct GsNatNegotiation {
    int socket;                         /* opened for this negotiation; -1: none */
    int gameSocket;                     /* the one to reach the other side with, or -1 */
    unsigned int cookie;                /* the same on both sides */
    int clientIndex;                    /* 0x0c: 0 or 1, differs between the sides */
    int state;                          /* 0x10: NAT_STATE_... */
    int isRegistered[3];                /* 0x14: the answer to each register packet has come */
    int retries;                        /* 0x20 */
    int retryLimit;                     /* 0x24: tried again while retries is at most this */
    unsigned int deadline;              /* 0x28: next try, or end of the state, in ms */
    unsigned int peerAddress;           /* 0x2c */
    unsigned short peerPort;            /* 0x30: in host byte order */
    unsigned char hasPeerPing;          /* 0x32: a ping of the other side has arrived */
    unsigned char hasAnsweredPing;      /* 0x33: a ping that says so was sent */
    void (*progress)(int state, void *user);
    /* 0x38: a result of 0 is success; `peer` is null otherwise */
    void (*completed)(int result, int socket, SocketAddress *peer, void *user);
    void *user;                         /* 0x3c */
} GsNatNegotiation;                     /* 0x40 bytes */

/* A ping, and the server's message about the other side's address. */
typedef struct {
    unsigned char marker[6];            /* gGsNatPacketMarker */
    unsigned char version;              /* NAT_PACKET_VERSION */
    unsigned char type;                 /* NAT_PACKET_... */
    unsigned int cookie;                /* 0x08: in network byte order */
    unsigned int address;               /* 0x0c */
    unsigned short port;                /* 0x10: in network byte order */
    unsigned char hasPeerPing;          /* 0x12: the sender has got a ping */
    unsigned char status;               /* 0x13: ping: 0 while the sender is still pinging, or 1;
                                         * from the server: not 0 is an error */
} GsNatPacket;                          /* 0x14 bytes */

GsNatNegotiation *GsNat_FindNegotiation(int cookie);
void GsNat_CancelNegotiation(int cookie);
int GsNat_ResolveServers(void);         /* 0: at least one address was not found */
/* The address of `host`, or of the game's own subdomain of `domain` if `host` is null; 0 if it is
 * not found. */
unsigned int GsNat_ResolvePrefixedHost(char *host, char *domain);
int GsNat_ResolveHost(char *host);
int GsNat_SendDatagram(int socket, unsigned int address, int port, void *data, int size);
int GsNat_GetLocalNetworkPort(int socket);      /* in network byte order; 0 if it fails */
void GsNat_SendCommand7AndSetDeadline(GsNatNegotiation *negotiation);      /* sends a ping */

/* ---- GsReport: this console's entry on the server list ---- */

/* The second argument of GsReport_SendServerReport, sent as \statechanged\ unless it is 0. */
enum {
    REPORT_PERIODIC = 0,
    REPORT_CHANGED = 1,
    REPORT_STOPPING = 2,
    REPORT_NOT_ANSWERED = 3             /* the server has not reacted to the first report yet */
};

/* Which keys: of the server, or repeated for each player or team. */
enum { REPORT_SERVER_KEYS = 0, REPORT_PLAYER_KEYS = 1, REPORT_TEAM_KEYS = 2 };  /* 1, 2: (guess) */

#define REPORT_BUFFER_SIZE 0x800
#define REPORT_MAX_KEYS 254             /* also the highest key id */
#define REPORT_MIN_INTERVAL_MSEC 10000
#define REPORT_INTERVAL_MSEC 60000
#define REPORT_KEEP_ALIVE_MSEC 20000
#define REPORT_RETRY_LIMIT 4            /* given up when retryCount has reached this */
#define REPORT_ERROR_NO_ANSWER 5

/* A packet that is being put together. */
typedef struct GsReportBuffer {
    char data[REPORT_BUFFER_SIZE];
    int len;                            /* 0x800 */
} GsReportBuffer;                       /* 0x804 bytes */

typedef struct GsReportKeyList {
    unsigned char keys[0x100];
    int count;                          /* 0x100 */
} GsReportKeyList;                      /* 0x104 bytes */

typedef void (*GsReportServerValueCallback)(int key, GsReportBuffer *buffer, void *user);
typedef void (*GsReportIndexedValueCallback)(int key, int index, GsReportBuffer *buffer,
                                             void *user);
typedef void (*GsReportKeysCallback)(int kind, GsReportKeyList *list, void *user);
typedef int (*GsReportCountCallback)(int kind, void *user);
typedef void (*GsReportErrorCallback)(int error, char *message, void *user);
typedef void (*GsReportNatCallback)(unsigned int cookie, void *user);
typedef void (*GsReportMessageCallback)(unsigned char *data, int size, void *user);
typedef void (*GsReportAddressCallback)(unsigned int address, unsigned short port, void *user);

typedef struct GsReport {
    int socket;                         /* -1: stopped */
    char gameName[0x40];                /* 0x04 */
    char secretKey[0x40];               /* 0x44 */
    signed char id[4];                  /* 0x84: random; tells this entry from others */
    /* 0x88: the game's functions that write a value or list keys and players */
    GsReportServerValueCallback writeServerValue;
    GsReportIndexedValueCallback writePlayerValue;
    GsReportIndexedValueCallback writeTeamValue;
    GsReportKeysCallback listKeys;      /* 0x94 */
    GsReportCountCallback getCount;     /* 0x98 */
    GsReportErrorCallback failed;       /* 0x9c */
    GsReportNatCallback natRequested;   /* 0xa0: another console wants to negotiate */
    GsReportMessageCallback received;   /* 0xa4: a message of another console, via the server */
    GsReportAddressCallback addressFound;       /* 0xa8: the public address is known or changed */
    int lastReportTime;                 /* 0xac: in ms, 0 for never */
    int lastSendTime;                   /* 0xb0: the same, or a later keep-alive packet */
    int isChangePending;                /* 0xb4: send a report as soon as the interval allows */
    int retryCount;                     /* 0xb8: above 0 while the report is repeated, 1 at the
                                         * start; 0 after a query with a good prefix or when
                                         * given up, -1 after an error message of the server */
    int isPublic;                       /* 0xbc: report to the server */
    int port;                           /* 0xc0: \localport\ */
    int ownsSocket;                     /* 0xc4: read queries from it here, close it at the end */
    int usesNat;                        /* 0xc8: \natneg\ */
    SocketAddress server;               /* 0xcc */
    void (*unkd4)(signed char *data, int size, SocketAddress *from);    /* packets with ';' */
    int recentIds[10];                  /* 0xd8: of client messages, to drop repeats */
    int recentIndex;                    /* 0x100: the newest of them */
    unsigned int publicAddress;         /* 0x104 */
    unsigned short publicPort;          /* 0x108 */
    void *user;                         /* 0x10c */
} GsReport;                             /* 0x110 bytes */

extern GsReport *gGsReportDefault;         /* used when a function gets null */

/* Starts reporting; `out` gets the new entry, null uses the one built in. Returns 0, or 3 if the
 * server's address was not found. */
int GsReport_InitReporting(GsReport **out, int socket, int port, const char *gameName,
                           const char *secretKey, int isPublic, int usesNat,
                           GsReportServerValueCallback writeServerValue,
                           GsReportIndexedValueCallback writePlayerValue,
                           GsReportIndexedValueCallback writeTeamValue,
                           GsReportKeysCallback listKeys, GsReportCountCallback getCount,
                           GsReportErrorCallback failed, void *user);
void GsReport_UpdateReporting(GsReport *report);
void GsReport_UpdateReportTimers(GsReport *report);
void GsReport_ReportStateChange(GsReport *report);
void GsReport_SendServerReport(GsReport *report, int reason);
void GsReport_SendKeepAlive(GsReport *report);   /* sends a keep-alive packet */
void GsReport_ReceiveQueries(GsReport *report);
void GsReport_AppendKeyId(GsReportKeyList *list, int key);
void GsReport_AppendString(GsReportBuffer *buffer, char *text);
void GsReport_AppendInt(GsReportBuffer *buffer, int value);     /* as a text */
/* Starts a packet: `tag`, then the 4 bytes at `id`. */
void GsReport_InitPacketHeader(GsReportBuffer *buffer, int tag, const unsigned char *id);
/* The values of `count` keys of one kind; 255 for all keys, then with their names. */
void GsReport_AppendGroupValues(GsReport *report, GsReportBuffer *buffer, int kind, int count,
                                unsigned char *keys);
/* The same for the three kinds. */
void GsReport_AppendFieldGroups(GsReport *report, GsReportBuffer *buffer, int serverCount,
                                unsigned char *serverKeys, int playerCount,
                                unsigned char *playerKeys, int teamCount, unsigned char *teamKeys);
/* The same with the counts and keys of a query. */
void GsReport_AppendRequestedValues(GsReport *report, GsReportBuffer *buffer, unsigned char *data,
                                    int size);
void GsReport_HandleQueryPacket(GsReport *report, signed char *data, int size, SocketAddress *from);
int GsReport_CheckAndRecordId(GsReport *report, int id);        /* 1: it is in recentIds already */
void GsReport_DispatchClientMessage(GsReport *report, unsigned char *data, int size);
void GsReport_UpdateEndpointAndNotify(GsReport *report, char *text);
void GsReport_AppendTextFields(GsReport *report, GsReportBuffer *buffer, int kind);
void GsReport_BuildTextReply(GsReport *report, GsReportBuffer *buffer);
void GsReport_AppendChallengeReply(GsReport *report, GsReportBuffer *buffer, char *challenge, int size);
void GsReport_EncryptBytes(void *key, int keySize, void *data, int size);   /* encrypts `data` in place */
/* Base64 with a final zero, but a short last group is filled up with zero bytes: always 4
 * characters per group, never '='. */
void GsReport_EncodeBase64(void *data, int size, char *text);
int GsReport_ResolveSockAddr(char *host, int port, void *addressOut, HostEntry **entryOut);
void GsReport_SetAddressCallback(GsReport *report, GsReportAddressCallback callback);
void GsReport_SetClientMessageCallback(GsReport *report, GsReportMessageCallback callback);
void GsReport_SetNatCookieCallback(GsReport *report, GsReportNatCallback callback);

/* ---- GsQuery: questions to servers ---- */

typedef struct GsServer GsServer;       /* a server found; the browser owns it */
typedef struct GsQuery GsQuery;

/* The second argument of GsQuery.callback. */
enum { QUERY_ANSWERED = 0, QUERY_TIMED_OUT = 1, QUERY_ALL_DONE = 2 };

/* Servers in a row; each points to the next. */
typedef struct {
    GsServer *head;
    GsServer *tail;
    int count;
} GsServerQueue;                        /* 0x0c bytes */

struct GsQuery {
    int protocol;                       /* 1: binary packets, else texts with \key\value\ */
    int maxActive;                      /* 0x04 */
    GsServerQueue active;               /* 0x08: until answered or timed out */
    GsServerQueue waiting;              /* 0x14 */
    int socket;                         /* 0x20 */
    int replySocket;                    /* 0x24 (guess) */
    int publicAddress;                  /* 0x28: this console's; for servers behind it (guess) */
    unsigned char keys[20];             /* 0x2c: the keys to ask for */
    int keyCount;                       /* 0x40 */
    void (*callback)(GsQuery *query, int event, GsServer *server, void *user);      /* 0x44 */
    void *user;                         /* 0x48 */
};                                      /* 0x4c bytes; the browser has its server list after it */

void GsQuery_UpdateQueries(GsQuery *query);
void GsQuery_CancelServerQuery(GsQuery *query, GsServer *server);
void GsQuery_ReceiveReplies(GsQuery *query, int fromReplySocket);
void GsQuery_ExpireQueries(GsQuery *query);
/* Moves servers from `waiting` to `active`, up to maxActive. */
void GsQuery_StartQueuedQueries(GsQuery *query);
/* Puts a server into `active` and asks it, except when its state has GS_SERVER_UNK20: then nothing
 * is sent. */
void GsQuery_QueueAndMaybeSendQuery(GsQuery *query, GsServer *server);
int GsQuery_RemoveServer(GsServerQueue *queue, GsServer *server);   /* 1 if it was there */
GsServer *GsQuery_PopServer(GsServerQueue *queue);

/* ---- GsData: requests to the data server ---- */

/* GsDataRequest.type, with the key of the reply */
enum {
    DATA_REQUEST_AUTH = 0,              /* \pauthr\ */
    DATA_REQUEST_GET = 1,               /* \getpdr\ */
    DATA_REQUEST_SET = 2,               /* \setpdr\ */
    DATA_REQUEST_PROFILE_ID = 3         /* \getpidr\ */
};

/* The function of a request, by its type. */
typedef union {
    void (*auth)(int localId, int profileId, int result, char *data, int user);
    void (*get)(int localId, int profileId, int unk0c, int unk10, int result, int modified,
                char *data, int size, int user);
    void (*set)(int localId, int profileId, int unk0c, int unk10, int result, int modified,
                int user);
    void (*profileId)(int localId, int profileId, int result, int user);
} GsDataCallback;

/* A request that waits for its reply. */
typedef struct {
    int type;                           /* DATA_REQUEST_... */
    int localId;                        /* \lid\ */
    int profileId;                      /* 0x08: \pid\; for auth and profile id requests 0 until
                                         * the reply tells it */
    int unk0c, unk10;
    int user;                           /* 0x14 */
    GsDataCallback callback;            /* 0x18: may be null */
} GsDataRequest;                        /* the size is not proven: nothing here creates one */

extern DArray *gGsDataRequests;           /* of GsDataRequest */

char *GsData_GetReplyField(char *reply, char *key);     /* empty if the key is missing */
int GsData_FindRequest(int type, int localId, int profileId);   /* an index, or -1 */
/* Calls the function of a request and removes the request. */
void GsData_CompleteRequest(int index, int result, int modified, char *data, int size);

/* ---- Helpers of all parts ---- */

void DArray_InsertSorted(DArray *array, void *item, CompareFunction compare);
HashTable *GsHash_CreateTable(int elemSize, int bucketCount, int capacity, HashFunction hash,
                              CompareFunction compare, void (*disposeItem)(void *item));

int Gs_GetMilliseconds(void);
int Gs_OpenSocket(int family, int type, int protocol);  /* -1: failed */
int Gs_BindSocket(int socket, SocketAddress *address, unsigned char length);
int Gs_GetSocketAddress(int socket, unsigned char *addressOut, int *length);
int Gs_SendDatagram(int socket, const void *data, int size, int flags, const SocketAddress *to,
                    int toLength);      /* -1: failed */
int Gs_ParseIpv4Address(char *text);    /* -1: not an address */
HostEntry *SOC_GetHostByName(char *name);
void Gs_DoNothing(void);

#endif /* GAME_DATAGRAMS_H_ */
