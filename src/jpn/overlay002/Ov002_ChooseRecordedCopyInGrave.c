#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"

/* The effect's value holds a copy. It becomes the target if it is in a grave. */
int Ov002_ChooseRecordedCopyInGrave(Ov002Effect *effect) {
    u32 location = Ov002_FindCard(effect->eventCopy);
    int area = ((int)(u16)location >> 8) & 0xff;

    if (area == GRAVE) {
        Ov002_AddListTarget(effect, location & 0xff, GRAVE, effect->eventCopy);
    }
    return 1;
}
