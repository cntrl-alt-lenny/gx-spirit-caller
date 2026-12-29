#include "../game/ov002_buttons.h"
#include "ov002_core.h"
#include "../game/scene2d.h"

struct SoundEntry;

void Ov002_PressActionButton(Ov002ActionMenu *menu, int button) {
    if (menu->actions[button] < 0) {
        return;
    }
    Ov002_StartActionButtonDelay(menu, button);
    Sound_PlayEffect(58, -1, 0, 1);
}
