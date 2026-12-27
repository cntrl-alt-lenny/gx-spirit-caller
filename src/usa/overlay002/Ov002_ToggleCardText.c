#include "../game/ov002_view.h"

extern int Sound_PlayEffect(int sound, int slot, int value, int flags);
extern void Ov002_SetCardTextView(int showText);

void Ov002_ToggleCardText(Ov002ActionMenu *menu) {
    int wasVisible = data_ov002_022d0e4c.cardText;
    int showText = (wasVisible == 0) ? 1 : 0;
    int delay;

    if (showText != 0) {
        data_ov002_022d1a18.visible = 0;
        Sound_PlayEffect(0x56, -1, 0, 1);
    } else {
        Sound_PlayEffect(0x42, -1, 0, 1);
    }
    Ov002_SetCardTextView(showText);
    delay = data_ov002_022d0e4c.inputDelay;
    if (delay < 8) {
        delay = 8;
    }
    data_ov002_022d0e4c.inputDelay = delay;
    menu->hover = 0;
    menu->pressed = 1;
}
