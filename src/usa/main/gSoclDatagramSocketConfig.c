#include "../game/sockets.h"

/* The settings of a datagram socket. It has no send pipe of its own. */
SocketSettings gSoclDatagramSocketConfig = {
    SOCKET_DATAGRAM,   /* type */
    1,                 /* blocking */
    0x5c0,             /* recvBufferSize */
    1,                 /* consumeLimit */
    0,                 /* sendBufferSize */
    0,                 /* extraRecvBufferSize */
    0,                 /* writeBufferSize */
    0,                 /* ringSize */
    0x800,             /* datagramBytesLimit */
    { 0x800, 12, 32 }, /* recv */
    { 0, 0, 0 },       /* send */
};
