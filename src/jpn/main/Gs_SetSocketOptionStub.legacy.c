#include "../game/gs_sockets.h"

int Gs_SetSocketOptionStub(int unused0, int unused1, int unused2, void *unused3, int unused4) {
    return Gs_CheckSocketResult(0, -1);
}
