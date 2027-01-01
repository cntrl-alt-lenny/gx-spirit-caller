#include "game/runtime_state.h"
#include "game/script_views.h"
#include "game/angle_tables.h"

#include "game/script_state.h"

/* Changes a shared or local value: the value, the operation (SC_...) and `right`. From SC_RANDOM on
 * the old value is not used. A full turn of the angles is 256 and the results are in 256ths.
 * Returns 0 for an operation that does not exist. */
int ScriptObject_Calculate(ScriptObjectState *object, int operation, int index, int right) {
    int value = right;
    int left = ScriptObject_ReadOperand(object, OPERAND_VALUE, index);

    switch (operation) {
    case SC_ADD:
        value = (unsigned int)left + value;
        break;
    case SC_SUBTRACT:
        value = left - value;
        break;
    case SC_MULTIPLY:
        value = (unsigned int)left * value;
        break;
    case SC_DIVIDE:
        value = left / value;
        break;
    case SC_REMAINDER:
        value = left % value;
        break;
    case SC_AND:
        value = (unsigned int)left & value;
        break;
    case SC_OR:
        value = (unsigned int)left | value;
        break;
    case SC_XOR:
        value = (unsigned int)left ^ value;
        break;
    case SC_RANDOM:
        value = Rand_Next() % value;
        break;
    case SC_ABS:
        if (value < 0) {
            value = -value;
        }
        break;
    case SC_DIGITS: {
        int digits = 1;
        if (value < 0) {
            value = -value;
        }
        while (value >= 10) {
            value /= 10;
            digits++;
        }
        value = digits;
        break;
    }
    case SC_COS:
        value = gSinCosTable[((unsigned short)(value << 8) >> 4) * 2 + 1] >> 4;
        break;
    case SC_SIN:
        value = gSinCosTable[((unsigned short)(value << 8) >> 4) * 2] >> 4;
        break;
    default:
        return 0;
    }
    if (index >= SCRIPT_SHARED_VALUES) {
        ScriptObject_WriteLocalValue(object, index - SCRIPT_SHARED_VALUES, value);
    } else {
        Script_SetSharedValue(index, value);
    }
    return 1;
}
