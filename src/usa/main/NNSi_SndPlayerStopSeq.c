#include <nnsys/snd.h>

typedef struct {
    char pad_0[0x2c];
    unsigned char field_2c;
} Func02087954Obj;

extern void ForceStopSeq(void *p);
extern void SetPlayerPriority(void *p, int flag);

void NNSi_SndPlayerStopSeq(Func02087954Obj *player, int frames) {
    if (player == 0) {
        goto ret1;
    }
    if (player->field_2c == 0) {
        goto ret2;
    }
    if (frames == 0) {
        ForceStopSeq(player);
        return;
    }
    NNSi_SndFaderSet((char *)player + 0x1c, 0, frames);
    SetPlayerPriority(player, 0);
    player->field_2c = 2;
    return;
ret1:
    return;
ret2:
    return;
}
