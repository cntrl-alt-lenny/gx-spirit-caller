#include <nitro/mi.h>

typedef struct {
    char pad[0xa44];
    int kind;
    void *fn;
} Pool_02005b74;

extern Pool_02005b74 *data_02103c8c[];
extern void GXS_LoadOAM(void);
extern void GX_LoadOAM(void);
extern void func_02005c84(int which);

void func_02005b58(int which) {
    Pool_02005b74 *p;

    switch (which) {
    case 1:
        p = data_02103c8c[0];
        break;
    case 2:
        p = data_02103c8c[1];
        break;
    default:
        p = 0;
        break;
    }
    MIi_CpuClear16(0, p, 0xa4c);
    func_02005c84(which);
    p->kind = which;
    switch (which) {
    case 1:
        p->fn = GX_LoadOAM;
        break;
    case 2:
        p->fn = GXS_LoadOAM;
        break;
    }
}
