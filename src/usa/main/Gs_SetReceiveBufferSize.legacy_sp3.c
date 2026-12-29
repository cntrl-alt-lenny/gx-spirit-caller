#include "../game/gs_sockets.h"

int Gs_SetReceiveBufferSize(int sock, int size) {
    return Gs_SetSocketOptionStub(sock, 0xffff, 0x1002, &size, 4) != -1;
}
