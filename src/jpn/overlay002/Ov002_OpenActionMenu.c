#include "../game/ov002_buttons.h"

struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern void Ov002_SetActionMenuEntry(int *menu, int button, int action);

int Ov002_OpenActionMenu(Ov002ButtonPanel *self, int selectFirst) {
    int count;
    int button;

    count = self->count;
    if (count <= 0) {
        return count;
    }
    gOv002_DuelScene.inputState = 1;
    {
        int delay = gOv002_DuelScene.inputDelay;
        if (delay < 6) {
            delay = 6;
        }
        gOv002_DuelScene.inputDelay = delay;
    }
    Sound_PlayEffect(0x3a, 0x3a - 0x3b, 0, 1);
    self->current = selectFirst - 1;
    self->opening = 4;
    self->changed = 2;
    button = 0;
    count = self->count;
    if (count <= 0) {
        return count;
    }
    do {
        Ov002_SetActionMenuEntry((int *)self, button, self->actions[button]);
        count = self->count;
        button++;
    } while (button < count);
    return count;
}
