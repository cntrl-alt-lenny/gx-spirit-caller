#include "../game/script_objects.h"

/* A shared object is only the state of a script, nothing else has to go. */
int Script_ReleaseSharedObject(ScriptObjectState *object) {
    if (object->pc == 0) {
        return 0;
    }
    object->pc = 0;
    return 1;
}
