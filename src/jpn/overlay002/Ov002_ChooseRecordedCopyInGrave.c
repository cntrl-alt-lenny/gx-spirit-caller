#include "../game/ov002_effect_steps.h"

typedef struct {
    u32 copy : 9;
    u32 : 23;
} RecordedCopy;

extern u32 Ov002_FindCard(u32 copy);

/* The effect's value holds a copy. It becomes the target if it is in a grave. */
int Ov002_ChooseRecordedCopyInGrave(Ov002Effect *effect) {
    RecordedCopy *recorded = (RecordedCopy *)&effect->value;
    u32 location = Ov002_FindCard(recorded->copy);
    int area = ((int)(u16)location >> 8) & 0xff;

    if (area == GRAVE) {
        Ov002_AddListTarget(effect, location & 0xff, GRAVE, recorded->copy);
    }
    return 1;
}
