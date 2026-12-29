#include "../game/script_motion.h"
#include "../game/script_layers.h"
#include "../game/motion_functions.h"

#include "../game/script_objects.h"

int Script_UpdateMotion(ScriptObjectState *object, ScriptMotion *motion, ScriptVec *value) {
    int now;
    int start;
    ScriptVec target;
    ScriptVec result;
    ScriptMotionCommand **slot;
    int duration;
    ScriptMotionCommand *entry;

    now = (int)Script_GetFrame();
    slot = Script_GetMotionData(motion->slot, &start);
    if (slot == 0) {
        return 0;
    }
    entry = *slot;
    duration = (short)entry->durationAndMode;
    target.x = (short)ScriptObject_ReadOperand(object, ((entry->durationAndMode >> 20) & 15), (u16)entry->xy) << 4;
    target.y = (short)ScriptObject_ReadOperand(object, ((entry->durationAndMode >> 20) & 15),
        (u16)(entry->xy >> 16)) << 4;
    target.z = (short)ScriptObject_ReadOperand(object, ((entry->durationAndMode >> 20) & 15), (u16)entry->z) << 4;
    if (duration >= 0) {
        if (now - start >= duration) {
            if (motion->kind == MOTION_SHAKE) {
                target.x = 0;
                target.y = 0;
                target.z = 0;
            }
            motion->from = target;
            *value = target;
            Script_FreeMotionSlot(motion->slot);
            motion->slot = -1;
            motion->flags &= ~1;            /* active */
        } else {
            gScriptMotionFunctions[motion->kind](now - start, duration, motion, &target, &result);
            *value = result;
        }
    }
    return 1;
}
