#include "../game/ov002_buttons.h"
#include "../game/ov002_turn.h"
#include "../game/scene2d.h"

struct SoundEntry;

struct SoundEntry *Ov002_ConfirmPhaseChoice(void *menu, int phase) {
    Ov002_SelectPhase(phase);
    if (gOv002_DuelScene.cardText != 0) {
        Ov002_SetCardTextView(0);
    }
    Ov002_SetActionMenuActive(menu, 0);
    return Sound_PlayEffect(0x3a, 0x3a - 0x3b, 0, 1);
}
