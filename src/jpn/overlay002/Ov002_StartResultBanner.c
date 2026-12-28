#include "../game/ov002_status.h"

typedef struct {
    char _pad0[0xb88];
    int mode;
    char _pad1[0xb9c - 0xb88 - 4];
    int result;
} MainGameState;

extern MainGameState gSharedState;
extern void Ov002_LoadResultBanner(Ov002StatusPanel *self, int result, int unused2);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

void Ov002_StartResultBanner(Ov002StatusPanel *self) {
    int isOneOrTwo;
    int mode;

    if (self->enabled == 0) {
        return;
    }
    mode = gSharedState.mode;
    isOneOrTwo = 1;
    if (mode != 1 && mode != 2) {
        isOneOrTwo = 0;
    }
    if (!((isOneOrTwo && gSharedState.result != 0) || mode == 3)) {
        return;
    }
    self->resultBanner = 1;
    Ov002_LoadResultBanner(self, gSharedState.result, 0);
    Sound_PlayEffect(0x5e, -1, 0, 1);
}
