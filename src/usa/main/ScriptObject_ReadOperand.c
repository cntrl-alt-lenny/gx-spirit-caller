#include "../game/script_state.h"

/* Values 0 to 31 belong to the player. The rest belong to this object. */
int ScriptObject_ReadOperand(ScriptObjectState *object, int mode, int operand) {
    int result = 0;

    switch (mode) {
    case OPERAND_VALUE:
        if (operand >= SCRIPT_SHARED_VALUES) {
            result = ScriptObject_GetValue(object, operand - SCRIPT_SHARED_VALUES);
        } else {
            result = Script_GetSharedValue(operand);
        }
        break;
    case OPERAND_NUMBER:
        result = operand;
        break;
    }
    return result;
}
