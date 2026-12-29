#include "../game/socket_service.h"
#include "../game/socket_callbacks.h"

void FreeFunc_SOCL(void *p) {
    int *hdr;

    if (p == 0) {
        return;
    }
    hdr = (int *)p - 1;
    gSocFree(0, hdr, *hdr);
}
