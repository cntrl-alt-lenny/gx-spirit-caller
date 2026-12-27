#include "../game/script_state.h"

int ScriptObject_GetValueThunk(void *object, int index) {
    return ScriptObject_GetValue(object, index);
}
