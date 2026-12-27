#include "../game/ov002_buttons.h"

extern int Sound_PlayEffect(int sound, int slot, int value, int flags);
extern void Ov002_SetActionMenuEntry(int *menu, int button, int action);

int Ov002_OpenActionMenu(Ov002ButtonPanel *self, int selectFirst) {
    int count;
    int button;

    count = self->count;
    if (count <= 0) {
        return count;
    }
    data_ov002_022d0e4c.inputState = 1;
    {
        int delay = data_ov002_022d0e4c.inputDelay;
        if (delay < 6) {
            delay = 6;
        }
        data_ov002_022d0e4c.inputDelay = delay;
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
