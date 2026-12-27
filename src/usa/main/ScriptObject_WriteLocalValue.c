#include "../game/script_state.h"

int ScriptObject_WriteLocalValue(ScriptObjectState *object, int index, u32 value) {
    object->values[index] = (u16)value;
    return 1;
}
