#include "../game/script_objects.h"

typedef struct ScriptMotionCommand { u32 a, b, c; } Entry;
extern u32 Script_GetFrame(void);
struct ScriptMotionCommand;
extern struct ScriptMotionCommand **Script_GetMotionData(int index, int *id);
extern int (*gScriptMotionFunctions[])(int, int, ScriptMotion *, ScriptVec *, ScriptVec *);

int Script_UpdateMotion(ScriptObjectState *object, ScriptMotion *motion, ScriptVec *value) {
    int now;
    int start;
    ScriptVec target;
    ScriptVec result;
    Entry **slot;
    int duration;
    Entry *entry;

    now = (int)Script_GetFrame();
    slot = Script_GetMotionData(motion->slot, &start);
    if (slot == 0) {
        return 0;
    }
    entry = *slot;
    duration = (short)entry->a;
    target.x = (short)ScriptObject_ReadOperand(object, ((entry->a >> 20) & 15), (u16)entry->b) << 4;
    target.y = (short)ScriptObject_ReadOperand(object, ((entry->a >> 20) & 15),
        (u16)(entry->b >> 16)) << 4;
    target.z = (short)ScriptObject_ReadOperand(object, ((entry->a >> 20) & 15), (u16)entry->c) << 4;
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
