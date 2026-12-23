#include <nnsys/snd.h>

typedef struct {
    char pad_0[0x2c];
    unsigned char field_2c;
} Func02087954Obj;

extern void ForceStopSeq(void *p);
extern void SetPlayerPriority(void *p, int flag);

void NNSi_SndPlayerStopSeq(Func02087954Obj *a0, int a1) {
    if (a0 == 0) {
        goto ret1;
    }
    if (a0->field_2c == 0) {
        goto ret2;
    }
    if (a1 == 0) {
        ForceStopSeq(a0);
        return;
    }
    NNSi_SndFaderSet((char *)a0 + 0x1c, 0, a1);
    SetPlayerPriority(a0, 0);
    a0->field_2c = 2;
    return;
ret1:
    return;
ret2:
    return;
}
