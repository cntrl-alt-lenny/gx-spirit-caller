#include "../game/script_objects.h"

int Script_FreeModelMotions(ScriptModel *model) {
    int i;
    u8 *motionFlags = &model->motions[0].flags;

    for (i = 0; i < SCRIPT_MODEL_MOTIONS; i++, motionFlags += sizeof(ScriptMotion)) {
        if (model->motions[i].slot >= 0) {
            Script_FreeMotionSlot(model->motions[i].slot);
            model->motions[i].slot = -1;
            *motionFlags &= ~1;             /* active */
        }
    }
    model->active = 0;
    return 1;
}
