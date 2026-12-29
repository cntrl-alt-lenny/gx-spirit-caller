/* game/cps.h: TCP, UDP, IP, ARP and SSL of the Wi-Fi library (CPS).
 *
 * In our own words, from this game's matched code and the public protocols (Ethernet, ARP, IPv4,
 * ICMP, UDP, TCP, SSL 3.0, X.509). Multi-byte header fields are big-endian on the wire, except the
 * echo id and sequence of a ping.
 *
 * A thread registers a socket (CPS_SocRegister); the CPS_Soc... and CPS_Tcp... calls then act on
 * the socket of the running thread. The thread `tcpip` receives packets and wakes the waiting
 * socket's thread; CPS_RunNetworkMaintenance handles DHCP and timeouts.
 * game/dwc_http.h has the HTTP client's own view of CpsSocket and CpsSsl. */
#ifndef GAME_CPS_H_
#define GAME_CPS_H_

#include <nitro/os_thread.h>
#include "../game/cps_threads.h"
#include <nitro/types.h>
#include "../game/socket_callbacks.h"

typedef struct CpsSocket CpsSocket;
typedef struct CpsSsl CpsSsl;

/* ---- Byte order ---- */

#define NET_SWAP16(x) (((x) >> 8) | ((x) << 8))

static inline u16 Net_Swap16(int value) {
    return (value >> 8) | (value << 8);
}

/* 32 bits stored as two big-endian halves. */
static inline u32 Net_Read32(const u16 *half) {
    return (Net_Swap16(half[0]) << 16) | Net_Swap16(half[1]);
}

/* ---- Packet headers ---- */

#define CPS_MAC_SIZE 6

#define ETHER_TYPE_IP 0x800
#define ETHER_TYPE_ARP 0x806

typedef struct CpsEtherHeader {
    u8 destination[CPS_MAC_SIZE]; /* 0x00 */
    u8 source[CPS_MAC_SIZE];      /* 0x06 */
    u16 type;                     /* 0x0c: ETHER_TYPE_... */
} CpsEtherHeader;                 /* 0x0e */

#define ARP_REQUEST 1
#define ARP_REPLY 2

/* The addresses are pairs of halves: they are not on a 4-byte boundary. */
typedef struct CpsArpPacket {
    u16 hardwareType;              /* 0x00: 1, Ethernet */
    u16 protocolType;              /* 0x02: ETHER_TYPE_IP */
    u16 addressSizes;              /* 0x04: the MAC size byte, then the IP size byte */
    u16 operation;                 /* 0x06: ARP_REQUEST or ARP_REPLY */
    u8 senderMac[CPS_MAC_SIZE];    /* 0x08 */
    u16 senderIp[2];               /* 0x0e */
    u8 targetMac[CPS_MAC_SIZE];    /* 0x12 */
    u16 targetIp[2];               /* 0x18 */
} CpsArpPacket;                    /* 0x1c */

#define IP_PROTOCOL_ICMP 1
#define IP_PROTOCOL_TCP 6
#define IP_PROTOCOL_UDP 17

#define IP_MORE_FRAGMENTS 0x2000
#define IP_FRAGMENT_OFFSET 0x1fff /* in units of 8 bytes */

typedef struct CpsIpHeader {
    u8 versionIhl;      /* 0x00: the low half is the header length in words */
    u8 tos;             /* 0x01 */
    u16 totalLength;    /* 0x02 */
    u16 id;             /* 0x04 */
    u16 fragment;       /* 0x06: IP_MORE_FRAGMENTS and the offset */
    u8 ttl;             /* 0x08 */
    u8 protocol;        /* 0x09: IP_PROTOCOL_... */
    u16 checksum;       /* 0x0a */
    u16 source[2];      /* 0x0c */
    u16 destination[2]; /* 0x10 */
} CpsIpHeader;          /* 0x14 */

/* Summed with a TCP or UDP segment for its checksum; built in place of the end of the IP header. */
typedef struct CpsPseudoHeader {
    u16 source[2];      /* 0x00 */
    u16 destination[2]; /* 0x04 */
    u16 protocol;       /* 0x08: a zero byte, then IP_PROTOCOL_... */
    u16 length;         /* 0x0a */
} CpsPseudoHeader;      /* 0x0c */

#define TCP_FIN 0x01
#define TCP_SYN 0x02
#define TCP_RST 0x04
#define TCP_PSH 0x08
#define TCP_ACK 0x10
#define TCP_URG 0x20

typedef struct CpsTcpHeader {
    u16 sourcePort;      /* 0x00 */
    u16 destinationPort; /* 0x02 */
    u16 sequence[2];     /* 0x04 */
    u16 ack[2];          /* 0x08 */
    u8 dataOffset;       /* 0x0c: the high half is the header length in words */
    u8 flags;            /* 0x0d: TCP_... */
    u16 window;          /* 0x0e */
    u16 checksum;        /* 0x10 */
    u16 urgent;          /* 0x12 */
} CpsTcpHeader;          /* 0x14 */

typedef struct CpsUdpHeader {
    u16 sourcePort;      /* 0x00 */
    u16 destinationPort; /* 0x02 */
    u16 length;          /* 0x04: with this header */
    u16 checksum;        /* 0x06 */
} CpsUdpHeader;          /* 0x08 */

#define ICMP_ECHO_REPLY 0
#define ICMP_ECHO_REQUEST 8

typedef struct CpsIcmpHeader {
    u8 type;      /* 0x00: ICMP_... */
    u8 code;      /* 0x01 */
    u16 checksum; /* 0x02 */
    u16 id;       /* 0x04: send_ping leaves it and `sequence` in the console's byte order */
    u16 sequence; /* 0x06 */
} CpsIcmpHeader;  /* 0x08 */

/* Where the TCP, UDP or ICMP header starts in an Ethernet frame without IP options. */
#define CPS_TRANSPORT_OFFSET (sizeof(CpsEtherHeader) + sizeof(CpsIpHeader))

/* Most IP payload that send_ip puts in one frame. */
#define CPS_IP_FRAGMENT_SIZE 0x5c8

#define CPS_LOOPBACK_ADDRESS 0x7f000001

/* ---- The socket ---- */

/* CpsSocket.state: the TCP states, and two values for sockets without a connection. */
enum {
    CPS_STATE_CLOSED = 0,
    CPS_STATE_LISTEN = 1,
    CPS_STATE_SYN_SENT = 2,
    CPS_STATE_SYN_RECEIVED = 3,
    CPS_STATE_ESTABLISHED = 4,
    CPS_STATE_LAST_ACK = 6,
    CPS_STATE_FIN_WAIT_1 = 7,
    CPS_STATE_FIN_WAIT_2 = 8,
    CPS_STATE_CLOSING = 9,
    CPS_STATE_DATAGRAM = 10, /* UDP */
    CPS_STATE_PING = 11      /* ICMP echo */
};

/* CpsSocket.wait: what the socket's thread sleeps for. */
enum {
    CPS_WAIT_NONE = 0,
    CPS_WAIT_OPEN = 1,    /* connect or listen */
    CPS_WAIT_STREAM = 2,  /* TCP data or the end of the connection */
    CPS_WAIT_DATAGRAM = 3 /* a UDP or ICMP packet */
};

/* 0x64 bytes: tcp_send_rst clears one. */
struct CpsSocket {
    OSThread *thread; /* 0x00: the thread that uses it; NULL: not in use */
    int wait;         /* 0x04: CPS_WAIT_... */
    u8 state;         /* 0x08: CPS_STATE_... */
    u8 useSsl;        /* 0x09 */
    u16 localPort;    /* 0x0a: for a ping socket, the last echo sequence number */
    CpsSsl *ssl;      /* 0x0c */
    u32 connectTick;  /* 0x10: OS_GetTick() >> 16 when the SYN was sent or received */
    u32 localAddress; /* 0x14: the destination of the last SYN or UDP packet taken */
    u16 remotePort;   /* 0x18 */
    u16 setRemotePort;     /* 0x1a: as Cps_SetSocketEndpoints gave it */
    u32 remoteAddress;     /* 0x1c */
    u32 setRemoteAddress;  /* 0x20: as Cps_SetSocketEndpoints gave it */
    u32 receiveSequence;   /* 0x24: the next one expected from the peer */
    u32 sendSequence;      /* 0x28 */
    u16 peerWindow;        /* 0x2c */
    u16 peerMss;           /* 0x2e */
    u32 peerAck;           /* 0x30: the last acknowledgement number from the peer */
    u32 segmentCount;      /* 0x34: segments taken while established, since the last write began */
    /* 0x38: when it returns nonzero, receiveBuffer is free again */
    int (*udpCallback)(void *data, u32 size, CpsSocket *socket);
    u32 receiveCapacity; /* 0x3c */
    u8 *receiveBuffer;   /* 0x40 */
    u32 receiveLength;   /* 0x44: bytes waiting in receiveBuffer */
    u32 sendCapacity;    /* 0x48 */
    u8 *sendBuffer;      /* 0x4c: outgoing frames are built here */
    int extraRecvBufferSize;
    char *extraRecvBufferData;
    int writeBufferSize;
    u8 *pendingData;   /* 0x5c: data not yet sent */
    u32 pendingLength; /* 0x60 */
}; /* 0x64 */

/* ---- SSL 3.0 ---- */

/* CpsSsl.state: how far the handshake is. */
enum {
    CPS_SSL_NONE = 0,
    CPS_SSL_CLIENT_HELLO = 1,      /* received */
    CPS_SSL_SERVER_HELLO = 2,      /* received */
    CPS_SSL_CERTIFICATE = 3,       /* received and accepted */
    CPS_SSL_SERVER_HELLO_DONE = 4, /* received */
    CPS_SSL_CLIENT_KEY = 5,        /* received */
    CPS_SSL_FINISHED = 6,          /* received and correct */
    CPS_SSL_CHANGE_CIPHER = 7,     /* received: records are encrypted from here */
    CPS_SSL_ESTABLISHED = 8,
    CPS_SSL_FAILED = 9
};

/* Record types. */
#define SSL_CHANGE_CIPHER_SPEC 20
#define SSL_ALERT 21
#define SSL_HANDSHAKE 22
#define SSL_APPLICATION_DATA 23

/* Handshake message types. */
#define SSL_CLIENT_HELLO 1
#define SSL_SERVER_HELLO 2
#define SSL_CERTIFICATE 11
#define SSL_SERVER_HELLO_DONE 14
#define SSL_CLIENT_KEY_EXCHANGE 16
#define SSL_FINISHED 20

#define SSL_RECORD_HEADER_SIZE 5
#define SSL_HANDSHAKE_HEADER_SIZE 4

/* CpsSsl.cipherSuite. */
#define SSL_RSA_RC4_128_MD5 4
#define SSL_RSA_RC4_128_SHA 5

#define CPS_MD5_SIZE 16
#define CPS_SHA1_SIZE 20
#define CPS_RC4_KEY_SIZE 16
#define CPS_SSL_SECRET_SIZE 0x30
#define CPS_SSL_RANDOM_SIZE 0x20
#define CPS_SSL_SESSION_ID_SIZE 0x20

typedef struct CpsMd5 {
    u32 state[4];              /* 0x00 */
    u32 countLow, countHigh;   /* 0x10 */
    u8 block[64];              /* 0x18 */
} CpsMd5;                      /* 0x58 */

typedef struct CpsSha1 {
    u32 state[5];              /* 0x00 */
    u32 countHigh, countLow;   /* 0x14 */
    u8 block[64];              /* 0x1c */
} CpsSha1;                     /* 0x5c */

typedef struct CpsRc4 {
    u8 i, j;
    u8 table[256];
} CpsRc4; /* 0x102 */

/* A root certificate, or the key of an issuer. */
typedef struct CpsSslPublicKey {
    char *name;         /* 0x00: its distinguished name */
    int modulusLength;  /* 0x04 */
    u8 *modulus;        /* 0x08 */
    int exponentLength; /* 0x0c */
    u8 *exponent;       /* 0x10 */
} CpsSslPublicKey;

/* RSA with the two primes, as decrypt_premaster_secret uses it. */
typedef struct CpsSslPrivateKey {
    int modulusLength;
    u8 *modulus;
    int pLength;
    u8 *p;
    int qLength;
    u8 *q;
    int dpLength;
    u8 *dp;
    int dqLength;
    u8 *dq;
    int qInverseLength;
    u8 *qInverse;
} CpsSslPrivateKey;

typedef struct CpsSslCertificate {
    int length;
    u8 *data;
} CpsSslCertificate;

/* What an object identifier in a certificate is: its index in gCpsCertOids. */
enum {
    CPS_OID_KEY_1 = 1,    /* a public key */
    CPS_OID_KEY_2 = 2,    /* a public key */
    CPS_OID_MD5_SIGNATURE = 3,
    CPS_OID_SHA1_SIGNATURE = 4,
    CPS_OID_COMMON_NAME = 5
};

/* 0x830 bytes: DwcHttp.ssl. */
struct CpsSsl {
    u8 masterSecret[CPS_SSL_SECRET_SIZE]; /* 0x000: the premaster secret first */
    u8 hasSessionId;                      /* 0x030 */
    u8 resumed;                           /* 0x031: a cached session is used again */
    u16 cipherSuite;                      /* 0x032: SSL_RSA_RC4_128_... */
    u8 clientRandom[CPS_SSL_RANDOM_SIZE]; /* 0x034 */
    u8 serverRandom[CPS_SSL_RANDOM_SIZE]; /* 0x054 */
    union {
        u8 sessionId[CPS_SSL_SESSION_ID_SIZE]; /* during the handshake */
        /* create_key_block writes up to five MD5 results here. At most 0x48 bytes are used, and the
         * two pointers then replace the rest. */
        u8 keyBlock[5 * CPS_MD5_SIZE];
        struct {
            u8 keyBlock[0x48];
            u8 *writeMacSecret; /* 0x0bc */
            u8 *writeKey;       /* 0x0c0 */
        } keys;
    } at74; /* 0x074 */
    u8 unk0c4[4];
    CpsRc4 writeCipher;    /* 0x0c8 */
    u8 pad1ca[2];
    u8 writeSequence[8];   /* 0x1cc: big-endian record number */
    u8 *readMacSecret;     /* 0x1d4: NULL until the keys are made */
    u8 *readKey;           /* 0x1d8 */
    u8 unk1dc[4];
    CpsRc4 readCipher;     /* 0x1e0 */
    u8 pad2e2[2];
    u8 readSequence[8];    /* 0x2e4 */
    CpsSha1 handshakeSha1; /* 0x2ec: of all handshake messages */
    CpsSha1 sha1;          /* 0x348: for MACs, keys and certificates */
    CpsMd5 handshakeMd5;   /* 0x3a4: of all handshake messages */
    CpsMd5 md5;            /* 0x3fc: for MACs, keys and certificates */
    u8 isServer;           /* 0x454 */
    u8 state;              /* 0x455: CPS_SSL_... */
    u8 hasData;            /* 0x456: `record` is kept for reading; only counts while there is one */
    u8 pad457;
    int signatureOid;      /* 0x458: CPS_OID_..._SIGNATURE, -1 if not read */
    int keyOid;            /* 0x45c: CPS_OID_KEY_..., -1 if not read */
    u8 *signedStart;       /* 0x460: the signed part of the certificate */
    u8 *signedEnd;         /* 0x464 */
    u8 digest[CPS_SHA1_SIZE]; /* 0x468: of the signed part */
    int digestLength;         /* 0x47c */
    CpsSslPublicKey issuerKey;  /* 0x480: from the next certificate; no name */
    u8 modulus[0x100];          /* 0x494: the server's public key */
    int modulusLength;          /* 0x594 */
    u8 exponent[8];             /* 0x598 */
    int exponentLength;         /* 0x5a0 */
    u8 *signature;              /* 0x5a4 */
    int signatureLength;        /* 0x5a8 */
    u8 pastDates;               /* 0x5ac: a date was read, so names now are the subject's */
    u8 pendingKeyOid;           /* 0x5ad: the next bit string holds a public key */
    u8 pendingNameOid;          /* 0x5ae: the next text is this attribute */
    u8 dateValid;               /* 0x5af */
    char issuer[0x100];         /* 0x5b0 */
    char subject[0x100];        /* 0x6b0 */
    char commonName[0x50];      /* 0x7b0: of the subject */
    char *serverName;           /* 0x800: the host name the certificate must have */
    u8 *certificate;            /* 0x804: the one being checked */
    u32 certificateLength;      /* 0x808 */
    u32 date;                   /* 0x80c: year << 16 | month << 8 | day */
    u32 (*certificateCallback)(u32 result, CpsSsl *ssl, int index); /* 0x810: gives the result */
    CpsSslPublicKey **rootCas;                                      /* 0x814 */
    int rootCaCount;                                                /* 0x818 */
    CpsSslPrivateKey *privateKey;                                   /* 0x81c: server side */
    CpsSslCertificate *serverCertificate;                           /* 0x820: server side */
    u8 *record;            /* 0x824: the record being received or read */
    u32 recordLength;      /* 0x828 */
    u32 recordPosition;    /* 0x82c: bytes received, then bytes read */
}; /* 0x830 */

/* auth_cert's result: a flag for the date, and a low byte that says why the signature was not
 * accepted. validate_signature gives CPS_CERT_BAD_SIGNATURE. */
#define CPS_CERT_UNKNOWN_CA 1
#define CPS_CERT_BAD_SIGNATURE 2
#define CPS_CERT_UNKNOWN_SIGNATURE 3
#define CPS_CERT_NO_KEY 4
#define CPS_CERT_BAD_DATE 0x8000

#define CPS_SSL_SESSION_COUNT 4

typedef struct CpsSslSession {
    u8 id[CPS_SSL_SESSION_ID_SIZE];       /* 0x00 */
    u8 masterSecret[CPS_SSL_SECRET_SIZE]; /* 0x20 */
    u32 tick;                             /* 0x50: when stored or last found by address */
    u32 address;                          /* 0x54: the server's; 0 for a session we serve */
    u16 port;                             /* 0x58 */
    u8 used;                              /* 0x5a */
    u8 pad5b;
} CpsSslSession; /* 0x5c */

/* ---- IP and ARP tables ---- */

#define CPS_ARP_ENTRY_COUNT 8

typedef struct CpsArpEntry {
    u32 address;          /* 0x00: 0 is free */
    u8 mac[CPS_MAC_SIZE]; /* 0x04 */
    u16 tick;             /* 0x0a: of the last use or news */
} CpsArpEntry;            /* 0x0c */

#define CPS_REASSEMBLY_COUNT 8
#define CPS_FRAGMENT_COUNT 8
#define CPS_REASSEMBLY_SIZE 0x1000

/* One IP packet that arrives in fragments. */
typedef struct CpsReassembly {
    u32 source;                   /* 0x00 */
    u16 count;                    /* 0x04: fragments here; 0 is free */
    u16 id;                       /* 0x06 */
    u16 end;                      /* 0x08: in units of 8 bytes; 0 until the last one is here */
    u16 length;                   /* 0x0a: of the whole payload */
    u16 starts[CPS_FRAGMENT_COUNT]; /* 0x0c: in units of 8 bytes */
    u16 ends[CPS_FRAGMENT_COUNT];   /* 0x1c */
    u32 tick;                     /* 0x2c: of the first fragment */
    u8 *payload;                  /* 0x30: in `buffer` */
    u8 *buffer;                   /* 0x34: the whole frame */
} CpsReassembly;                  /* 0x38 */

/* ---- Shared data ---- */

#include "../game/thread_state.h"
#include "../game/cps_addresses.h"
#include "../game/cps_alloc.h"
#include "../game/cps_link.h"
extern CpsSslSession gSslSessionCache[CPS_SSL_SESSION_COUNT];
extern u16 gSslCipherSuites[2]; /* the suites we offer and accept: SSL_RSA_RC4_128_... */

extern CpsArpEntry gArpCache[CPS_ARP_ENTRY_COUNT];

/* ---- Functions that several files use ---- */

/* Copies `size` bytes. */
extern void MI_CpuCopyBytes(const void *source, void *destination, u32 size);

/* The Internet checksum: calc_checksum_do adds `size` bytes to a sum, invert_checksum ends it. */
extern int calc_checksum(u8 *data, int size);
extern u16 calc_checksum_do(u8 *data, unsigned int size, unsigned int sum);
extern unsigned int invert_checksum(unsigned int sum);

/* `header` points at the transport header; the IP and Ethernet headers are built before it.
 * `data` follows the `length` bytes at `header` in the IP payload. */
extern void send_ip(void *header, u32 length, void *data, u32 size, u32 address, u8 protocol);
extern void send_packet(void *frame, int size, void *data, int dataSize);
extern void send_arprequest(u32 address);
extern void reg_arprequest(u8 *mac, u32 address, int create);
extern int no_need_inq(int address);
extern int get_targetip(int address); /* the address to ask ARP for: it or the gateway (guess) */
extern void *inq_arpcache(int address); /* the MAC address, or NULL */
extern int is_multicast(unsigned int address);

/* The last argument of the five below is not used. */
extern void send_tcp(void *data, u32 size, CpsSocket *socket, u32 flags, u32 unused);
extern void tcp_send_handshake(CpsSocket *socket, int flags, int unused);
extern void tcp_send_rst(CpsIpHeader *header, CpsTcpHeader *packet, u32 dataLength, int unused);
extern void tck_send_ack(struct CpsSocket *connection, int unused);
extern void tck_send_finack(struct CpsSocket *connection, int unused);

extern CpsSocket *find_socket(CpsIpHeader *header, CpsTcpHeader *packet);
extern void parse_mss(CpsTcpHeader *packet, CpsSocket *socket);

/* TCP. The write returns the bytes acknowledged. */
extern int CPSi_TcpWrite2Raw(u8 *first, u32 firstSize, u8 *second, int secondSize,
        CpsSocket *socket);
extern u8 *CPSi_TcpReadRaw(int *length, CpsSocket *socket);
extern int tcp_read_raw_nbytes(void *destination, int size, CpsSocket *socket); /* 0: all read */
extern void CPSi_SocConsumeRaw(int size, CpsSocket *socket);
extern int CPSi_TcpConnectRaw(CpsSocket *socket);
extern void CPSi_TcpShutdownRaw(CpsSocket *socket);

/* UDP and ping. */
extern u8 *udp_read_raw(int *length, CpsSocket *socket);

/* SSL. */
extern void CPSi_SslShutdown(CpsSocket *socket);
extern int CPSi_SslConnect(CpsSocket *socket);
extern u8 *CPSi_SslRead(int *length, CpsSocket *socket);
extern int parse_record(CpsSocket *socket); /* takes one record; returns CPS_SSL_... */
extern void parse_record_in_buf(CpsSsl *ssl, u8 *record); /* frees `record` or keeps it */
extern void update_digest(char *ssl, const void *data, int size); /* the handshake digests */
extern int make_ciphertext(CpsSsl *ssl, u8 *record); /* returns the new record size */
extern int make_plaintext(CpsSsl *ssl, u8 *record);
extern void create_key_block(CpsSsl *ssl);
extern void finished_md5(char *ssl, char *digest, int fromPeer);
extern void finished_sha1(CpsSsl *ssl, u8 *digest, int fromPeer);
extern void send_change_cipher_spec_and_finished(CpsSocket *socket);
extern int mustget_change_cipher_spec_and_finished(CpsSocket *socket); /* 0: both arrived */

extern int CPS_CalmDown(void);
extern void CPSi_rc4_crypt(CpsRc4 *ctx, unsigned char *data, int length);
extern void CPSi_rc4_init(unsigned char *ctx, unsigned char *key, int length);
extern void CPSi_sha1_result_prng(CpsSha1 *c, void *out);

extern CpsReassembly gIpFragments[CPS_REASSEMBLY_COUNT];
extern CpsSocket gCpsMaintenanceSocket;
extern CpsSocket gCpsResetSocket;

#endif
