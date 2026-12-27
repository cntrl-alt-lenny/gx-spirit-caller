#include "../game/script_state.h"

void ScriptObject_SetValue(void *object, int index, int value) {
    ScriptObject_WriteLocalValue(object, index, value);
}
