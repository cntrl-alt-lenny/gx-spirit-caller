#include "../game/gs_service_data.h"
#include "../game/gs_sockets.h"

int Gs_GetSocketError(int unused0) {
    return gGsLastSocketError;
}
