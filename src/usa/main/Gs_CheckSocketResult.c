#include "../game/gs_sockets.h"

extern int gGsLastSocketError;

int Gs_CheckSocketResult(int result, int fallback) {
    if (result < 0) {
        gGsLastSocketError = result;
        result = fallback;
    }
    return result;
}
