#include "../game/ov002_view.h"

struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern void Ov002_SetCardTextView(int showText);

void Ov002_ToggleCardText(Ov002ActionMenu *menu) {
    int wasVisible = gOv002_DuelScene.cardText;
    int showText = (wasVisible == 0) ? 1 : 0;
    int delay;

    if (showText != 0) {
        gOv002_DuelStatus.visible = 0;
        Sound_PlayEffect(0x56, -1, 0, 1);
    } else {
        Sound_PlayEffect(0x42, -1, 0, 1);
    }
    Ov002_SetCardTextView(showText);
    delay = gOv002_DuelScene.inputDelay;
    if (delay < 8) {
        delay = 8;
    }
    gOv002_DuelScene.inputDelay = delay;
    menu->hover = 0;
    menu->pressed = 1;
}
