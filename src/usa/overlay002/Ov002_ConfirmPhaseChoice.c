#include "../game/ov002_buttons.h"

extern void Ov002_SelectPhase(int phase);
extern void Ov002_SetCardTextView(int showText);
extern void Ov002_SetActionMenuActive(void *menu, int active);
extern int Sound_PlayEffect(int sound, int slot, int value, int flags);

int Ov002_ConfirmPhaseChoice(void *menu, int phase) {
    Ov002_SelectPhase(phase);
    if (data_ov002_022d0e4c.cardText != 0) {
        Ov002_SetCardTextView(0);
    }
    Ov002_SetActionMenuActive(menu, 0);
    return Sound_PlayEffect(0x3a, 0x3a - 0x3b, 0, 1);
}
