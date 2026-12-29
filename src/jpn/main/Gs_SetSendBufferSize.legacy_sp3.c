#include "../game/gs_sockets.h"

int Gs_SetSendBufferSize(int sock, int size) {
    return Gs_SetSocketOptionStub(sock, 0xffff, 0x1001, &size, 4) != -1;
}
