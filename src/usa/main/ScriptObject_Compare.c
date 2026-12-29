#include "../game/script_views.h"
#include "../game/script_state.h"

/* A single successful test is enough when several bits are set. */
int ScriptObject_Compare(ScriptObjectState *object, u32 flags, int index, int right) {
    int left = ScriptObject_ReadOperand(object, OPERAND_VALUE, index);

    if (flags & 1) {
        if (left == right) {
            return 1;
        }
    }
    if (flags & 2) {
        if (left != right) {
            return 1;
        }
    }
    if (flags & 4) {
        if (left > right) {
            return 1;
        }
    }
    if (flags & 8) {
        if (left < right) {
            return 1;
        }
    }
    if (flags & 0x10) {
        if (left & right) {
            return 1;
        }
    }
    if (flags & 0x20) {
        if (!(left & right)) {
            return 1;
        }
    }
    return 0;
}
