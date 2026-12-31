#include "../game/runtime_state.h"
#include "../game/script_views.h"
#include "../game/angle_tables.h"

#include "../game/script_state.h"

int ScriptObject_Calculate(ScriptObjectState *object, int operation, int index, int right) {
    int value = right;
    int left = ScriptObject_ReadOperand(object, OPERAND_VALUE, index);

    switch (operation) {
    case 0:
        value = (unsigned int)left + value;
        break;
    case 1:
        value = left - value;
        break;
    case 2:
        value = (unsigned int)left * value;
        break;
    case 3:
        value = left / value;
        break;
    case 4:
        value = left % value;
        break;
    case 5:
        value = (unsigned int)left & value;
        break;
    case 6:
        value = (unsigned int)left | value;
        break;
    case 7:
        value = (unsigned int)left ^ value;
        break;
    case 8:
        value = Rand_Next() % value;
        break;
    case 9:
        if (value < 0) {
            value = -value;
        }
        break;
    case 10: {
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
    case 11:
        value = gSinCosTable[((unsigned short)(value << 8) >> 4) * 2 + 1] >> 4;
        break;
    case 12:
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
