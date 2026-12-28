#include "../game/ov002_animation.h"

struct Script;
extern int Script_IsOpen(struct Script *script);
extern int Script_SetSharedValue(unsigned int index, unsigned int value);
extern int Script_GetSharedValue(int index);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

int Ov002_UpdateBattleDestructionEffect(Ov002Animation *self) {
    switch (self->step) {
    case 0: {
        Ov002BoardLocation selection = self->selected;
        int found = 0;
        int i;
        Ov002BoardLocation *other = self->current;
        for (i = 0; i < 2; i++, other++) {
            if (self->tasks[i]) {
                if (selection.player == other->player && selection.area == other->area) {
                    found = 1;
                    break;
                }
            }
        }
        if (found) {
            int mask = i == 0 ? 1 : 2;
            Script_SetSharedValue(0x14, mask | Script_GetSharedValue(0x14));
            self->taskIndex = i;
            self->battleActive = 1;
            self->step = 1;
            self->timer = 0;
        }
        break;
    }
    case 1:
        if (self->timer == 24) {
            Sound_PlayEffect(0x44, -1, 0, 1);
        }
        if (!Script_IsOpen(self->tasks[self->taskIndex])) {
            self->step = 2;
            self->timer = 0;
        }
        break;
    case 2:
        self->battleActive = 0;
        self->waiting = 0;
        self->sameZone = 0;
        self->recovery = EFFECT_RECOVERY_TICKS;
        self->mode = DUEL_EFFECT_NONE;
        return 0;
    }
    self->timer += 1;
    return 1;
}
