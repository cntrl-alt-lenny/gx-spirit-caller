#include "../game/scene2d.h"
#include "../game/ov002_status.h"

struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

void Ov002_StartResultBanner(Ov002StatusPanel *self) {
    int isOneOrTwo;
    int mode;

    if (self->enabled == 0) {
        return;
    }
    mode = gSharedState.duelType;
    isOneOrTwo = 1;
    if (mode != 1 && mode != 2) {
        isOneOrTwo = 0;
    }
    if (!((isOneOrTwo && gSharedState.duelResult != 0) || mode == 3)) {
        return;
    }
    self->resultBanner = 1;
    Ov002_LoadResultBanner(self, gSharedState.duelResult, 0);
    Sound_PlayEffect(0x5e, -1, 0, 1);
}
