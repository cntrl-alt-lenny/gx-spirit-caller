#ifndef GAME_SERVER_RECORD_H_
#define GAME_SERVER_RECORD_H_

#include "../game/buddy_service.h"

typedef struct GsServer GsServer;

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

#endif
