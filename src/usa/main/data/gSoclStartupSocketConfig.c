#include "../../game/sockets.h"

/* The startup socket has only a send pipe. */
SocketSettings gSoclStartupSocketConfig = {
    SOCKET_DATAGRAM_SENDER, 0,
    0, 0, 1514, 0, 0, 1771, 0,
    { 0, 0, 0 },
    { 2048, 13, 32 },
};
