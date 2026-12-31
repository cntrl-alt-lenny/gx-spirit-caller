#include "../game/sockets.h"

/* The settings of a stream socket. SOCLi_StartupCPS sets recvBufferSize and consumeLimit. */
SocketSettings gSoclSocketConfig = {
    SOCKET_STREAM,     /* type */
    1,                 /* blocking */
    0,                 /* recvBufferSize */
    0,                 /* consumeLimit */
    0x466,             /* sendBufferSize */
    0,                 /* extraRecvBufferSize */
    0,                 /* writeBufferSize */
    0x861,             /* ringSize */
    0,                 /* datagramBytesLimit */
    { 0x800, 12, 32 }, /* recv */
    { 0x800, 13, 32 }, /* send */
};
