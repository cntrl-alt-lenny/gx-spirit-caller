#include "../game/gs_sockets.h"
#include "../game/socket_service.h"

int SOC_SetResolverAddresses(unsigned int *pa, unsigned int *pb) {
    unsigned int b = *pb;
    unsigned int a = *pa;

    return SOCL_SetResolver(((a >> 24) & 0xff) | ((a >> 8) & 0xff00) | ((a << 8) & 0xff0000) | ((a << 24) & 0xff000000),
                         ((b >> 24) & 0xff) | ((b >> 8) & 0xff00) | ((b << 8) & 0xff0000) | ((b << 24) & 0xff000000));
}
