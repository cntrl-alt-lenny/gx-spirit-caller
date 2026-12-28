#include "../game/ov002_buttons.h"
#include "ov002_core.h"

extern void Ov002_StartActionButtonDelay(Ov002ActionMenu *obj, int button);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

void Ov002_PressActionButton(Ov002ActionMenu *menu, int button) {
    if (menu->actions[button] < 0) {
        return;
    }
    Ov002_StartActionButtonDelay(menu, button);
    Sound_PlayEffect(58, -1, 0, 1);
}
