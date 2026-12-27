#include <nitro/mi.h>

typedef struct MPCallback MPCallback;
typedef struct {
    int type;
    unsigned short a;
    unsigned short b;
    char pad[0x1c - 8];
} Params;

extern int WMi_StartMP(void *callback, void *recvBuffer, int recvSize, void *sendBuffer,
    int sendSize, Params *params);

int WM_StartMP(void (*callback)(MPCallback *), void *a1, int a2, void *a3, unsigned short a4,
    unsigned short a5) {
    Params p;

    Fill32(0, &p, sizeof(Params));
    p.type = 3;
    p.a = a5;
    p.b = a5;
    return WMi_StartMP(callback, a1, a2, a3, a4, &p);
}
