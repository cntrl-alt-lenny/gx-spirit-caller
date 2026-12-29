#include "../game/gs_service_data.h"
#include "../game/gs_sockets.h"

int Gs_CheckSocketResult(int result, int fallback) {
    if (result < 0) {
        gGsLastSocketError = result;
        result = fallback;
    }
    return result;
}
