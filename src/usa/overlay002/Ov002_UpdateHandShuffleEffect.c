#include "../game/ov002_animation.h"

struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

int Ov002_UpdateHandShuffleEffect(Ov002Animation *self) {
    int state = self->step;

    switch (state) {
    case 0:
        Sound_PlayEffect(0x33, -1, 0, 1);
        self->shufflePlayer = self->argument;
        self->shuffleProgress = 0;
        self->step = 1;
        self->timer = 0;
        break;
    case 1: {
        int distance = self->timer;
        if (distance > 8) {
            distance = HAND_SHUFFLE_TICKS - distance;
        }
        self->shuffleProgress = (distance << 8) / 8;
        if (self->timer >= 16) {
            self->step = 2;
            self->timer = 0;
        }
        break;
    }
    case 2:
        self->shuffleProgress = 0;
        self->recovery = EFFECT_RECOVERY_TICKS;
        self->mode = DUEL_EFFECT_NONE;
        return 0;
    default:
        break;
    }
    self->timer = self->timer + 1;
    return 1;
}
