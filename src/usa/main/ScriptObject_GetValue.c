#include "../game/script_state.h"

int ScriptObject_GetValue(ScriptObjectState *object, int index) {
    return object->values[index];
}
