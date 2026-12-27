#include <nitro/mi.h>

extern int data_021021b4;
extern int data_021021b0;
extern int data_021021ac;

typedef struct {
    char _pad0[0x4];
    int  f_4;
    char _pad8[0x4];
    int  f_c;
    char _pad10[0x4];
    int  f_14;
    char _pad18[0x4];
    int  f_1c;
    char _pad20[0x34];   /* total 0x54 */
} state_0208205c_t;

void NNS_G3dRenderObjInit(state_0208205c_t *p, int arg) {
    Fill32(0, p, 0x54);
    p->f_c = data_021021b4;
    p->f_14 = data_021021b0;
    p->f_1c = data_021021ac;
    p->f_4 = arg;
}
