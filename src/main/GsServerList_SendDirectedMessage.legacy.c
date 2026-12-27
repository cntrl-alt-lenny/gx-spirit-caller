#include "runtime/intrinsics.h"
typedef struct { int state; unsigned char pad[0x4ac]; int socket; } Obj;
typedef struct { unsigned char pad[0x4b0]; int field_4b0; } Obj_0206adfc_t;
extern int func_02054cf8(int sock, const void *buf, int len, int flags);
extern int GsServerList_SendListRequest(void *, int, int, int flags, int extra);
extern int func_0206adfc(Obj_0206adfc_t *, void *, int);
typedef struct { unsigned char b[4]; } Bytes4;
int GsServerList_SendDirectedMessage(Obj *o, unsigned int addr, unsigned short port, void *data, int len) {
    unsigned short size;
    unsigned char packet[16];
    int result;
    if (o->state == 1) GsServerList_SendListRequest(o, 0, 0, 2, 0);
    if (o->state == 1) return 3;
    size = (((unsigned short)(len + 9) >> 8) & 0xff) | (((unsigned short)(len + 9) << 8) & 0xff00);
    __memcpy(packet, &size, 2);
    packet[2] = 2;
    __memcpy(packet + 3, &addr, 4);
    __memcpy(packet + 7, &port, 2);
    result = func_0206adfc((Obj_0206adfc_t *)o, packet, 9);
    if (result != 0) return result;
    if (func_02054cf8(o->socket, data, len, 0) < 0) return 3;
    return 0;
}





