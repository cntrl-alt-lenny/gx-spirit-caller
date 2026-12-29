#include "../game/gs_sockets.h"

extern int gGsLastSocketError;

int Gs_GetSocketError(int unused0) {
    return gGsLastSocketError;
}
