#ifndef GAME_SERVER_QUERY_H_
#define GAME_SERVER_QUERY_H_

#include "server_record.h"

#define GS_MAX_REQUESTED_KEYS 20

typedef struct GsQuery GsQuery;
typedef GsQuery GsQueryEngine;
typedef void (*GsQueryCallback)(GsQuery *engine, int event, GsServer *server, void *arg);

/* The browser and the datagram handlers use the same queues and callback. */
struct GsQuery {
    int protocol;                       /* 1 for binary queries, otherwise text */
    int maxQueries;
    GsServerQueue active;               /* 0x08 */
    GsServerQueue pending;
    int socket;                         /* 0x20 */
    int replySocket;                    /* 0x24 (guess) */
    unsigned int publicAddress;         /* ours, as the list server reports it */
    unsigned char requestedKeys[GS_MAX_REQUESTED_KEYS];
    int numRequestedKeys;
    GsQueryCallback callback;
    void *arg;
};                                      /* 0x4c bytes */

void GsQuery_UpdateQueries(GsQuery *query);

#endif
