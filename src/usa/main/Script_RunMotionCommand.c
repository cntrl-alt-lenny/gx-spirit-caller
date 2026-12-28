#include "../game/script_objects.h"

extern u32 Script_GetFrame(void);
extern int Script_AllocMotionSlot(int val);
extern int Script_WriteMotionData(int idx, int *src, int n);
struct ScriptMotionCommand;
extern struct ScriptMotionCommand **Script_GetMotionData(int index, int *id);
extern int (*gScriptMotionFunctions[])(int, int, ScriptMotion *, ScriptVec *, ScriptVec *);

enum { MOTION_COMMAND_WORDS = 3 };

/* Returns 1 while the object has to wait at this command. */
int Script_RunMotionCommand(ScriptObjectState *object, ScriptMotion *motion, ScriptVec *value) {
    int active = 0;
    int duration;
    int now;
    ScriptVec target;
    ScriptVec result;
    int start;

    now = (int)Script_GetFrame();
    target.x = (short)ScriptObject_ReadOperand(object, FIRST_MODE(object->pc[0]),
        (u16)object->pc[1]) << 4;
    target.y = (short)ScriptObject_ReadOperand(object, FIRST_MODE(object->pc[0]),
        (u16)(object->pc[1] >> 16)) << 4;
    target.z = (short)ScriptObject_ReadOperand(object, FIRST_MODE(object->pc[0]),
        (u16)object->pc[2]) << 4;
    duration = (short)object->pc[0];
    if (duration == 0) {
        if (motion->active) {
            Script_FreeMotionSlot(motion->slot);
            motion->slot = -1;
            motion->active = 0;
        }
        if (motion->kind == MOTION_SHAKE) {
            target.x = 0;
            target.y = 0;
            target.z = 0;
        }
        motion->from = target;
        *value = target;
        object->pc += MOTION_COMMAND_WORDS;
        return 0;
    }
    switch (SECOND_MODE(object->pc[0])) {
    case 2:
        if (motion->active) {
            Script_FreeMotionSlot(motion->slot);
            motion->slot = -1;
            motion->active = 0;
        }
        object->pc += MOTION_COMMAND_WORDS;
        break;
    case 0:
        if (motion->active) {
            active = 1;
        } else {
            if (motion->slot < 0) {
                motion->slot = Script_AllocMotionSlot(now);
            }
            Script_GetMotionData(motion->slot, &start);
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
                motion->active = 0;
                object->pc += MOTION_COMMAND_WORDS;
            } else {
                gScriptMotionFunctions[motion->kind](now - start, duration, motion, &target,
                    &result);
                *value = result;
                active = 1;
            }
        }
        break;
    case 1:
        if (motion->active) {
            active = 1;
        } else {
            motion->slot = Script_AllocMotionSlot((int)Script_GetFrame());
            Script_WriteMotionData(motion->slot, (int *)&object->pc, 1);
            motion->active = 1;
            object->pc += MOTION_COMMAND_WORDS;
        }
        break;
    }
    return active;
}
