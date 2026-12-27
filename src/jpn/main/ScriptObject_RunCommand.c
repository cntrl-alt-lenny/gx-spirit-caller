#include "../game/script_state.h"

/* Replace the script in the given slot, or the current one when slot is null. */
extern int Script_ReplaceObjects(Script *obj, u32 *list);
extern int ScriptObject_Calculate(ScriptObjectState *object, int operation, int index, int right);
extern int ScriptObject_Compare(ScriptObjectState *object, u32 flags, int index, int right);

enum {
    CMD_CALL = 0x10,
    CMD_RETURN = 0x11,
    CMD_SKIP = 0x12,
    CMD_STOP = 0xf0,
    CMD_WAIT = 0xf2,
    CMD_SET = 0xf5,
    CMD_COPY = 0xf6,
    CMD_CALCULATE = 0xf7,
    CMD_JUMP = 0xf8,
    CMD_BRANCH = 0xf9,
    CMD_WAIT_UNTIL = 0xfa,
    CMD_JUMP_IF = 0xfb,
    CMD_ADD_EVENT = 0xfc,
    CMD_CLEAR_EVENTS = 0xfd,
    CMD_REPLACE = 0xfe,
    CMD_REQUEST = 0xff,
};

/* Run the common commands until the object must wait (1) or its own command
 * handler must take over (0). SET and COPY leave shared values 28 to 31 alone. */
int ScriptObject_RunCommand(ScriptObjectState *object) {
    int stop = 0;
    int finished = 0;
    u32 *start = object->pc;
    int target, destination, branch;
    u32 word;
    int i;

    while (!stop && !finished) {
        word = *object->pc;
        switch (word >> 24) {
        case CMD_SKIP:
            object->pc++;
            break;
        case CMD_STOP:
            stop = 1;
            break;
        case CMD_CALL:
            for (i = 0; i < SCRIPT_CALLS; i++) {
                if (!object->stack[i]) {
                    break;
                }
            }
            object->stack[i] = object->pc + 2;
            object->pc = (u32 *)object->pc[1];
            break;
        case CMD_RETURN:
            for (i = SCRIPT_CALLS - 1; i >= 0; i--) {
                if (object->stack[i]) {
                    break;
                }
            }
            object->pc = object->stack[i];
            object->stack[i] = 0;
            break;
        case CMD_WAIT:
            if (object->timer < ScriptObject_ReadOperand(object, (word >> 16) & 0xff, (u16)word)) {
                stop = 1;
            } else {
                object->pc++;
            }
            break;
        case CMD_SET: {
            target = (word >> 16) & 0xff;
            if (target >= SCRIPT_SHARED_VALUES) {
                ScriptObject_WriteLocalValue(object, target - SCRIPT_SHARED_VALUES, (u16)word);
            } else if (target < 28) {
                Script_SetSharedValue(target, (u16)word);
            }
            object->pc++;
            break;
        }
        case CMD_COPY: {
            int value;

            destination = (word >> 16) & 0xff;
            value = word & 0xff;
            if (destination >= SCRIPT_SHARED_VALUES) {
                ScriptObject_WriteLocalValue(object, destination - SCRIPT_SHARED_VALUES,
                    ScriptObject_ReadOperand(object, OPERAND_VALUE, value));
            } else if (destination < 28) {
                Script_SetSharedValue(destination,
                    ScriptObject_ReadOperand(object, OPERAND_VALUE, value));
            }
            object->pc++;
            break;
        }
        case CMD_CALCULATE: {
            int value;

            value = (short)ScriptObject_ReadOperand(object, (word >> 16) & 0xff,
                (u16)object->pc[1]);
            ScriptObject_Calculate(object, (word >> 8) & 0xff, word & 0xff, value);
            object->pc += 2;
            break;
        }
        case CMD_JUMP:
            object->pc = (u32 *)object->pc[1];
            break;
        case CMD_BRANCH: {
            int count, value;

            branch = (word >> 16) & 0xff;
            count = word & 0xff;
            value = (short)ScriptObject_ReadOperand(object, OPERAND_VALUE, (word >> 8) & 0xff);
            if (value < 0) {
                stop = 1;
            } else if (value >= count) {
                object->pc += count + 1;
            } else {
                switch (branch) {
                case 0:
                    object->pc = (u32 *)object->pc[value + 1];
                    break;
                case 1:
                    for (i = 0; i < SCRIPT_CALLS; i++) {
                        if (!object->stack[i]) {
                            break;
                        }
                    }
                    object->stack[i] = object->pc + count + 1;
                    object->pc = (u32 *)object->pc[value + 1];
                    break;
                case 2:
                    Script_ReplaceObjects(0, (u32 *)object->pc[value + 1]);
                    Script_SetRequestFlags(REQUEST_REPLACED);
                    stop = 1;
                    break;
                }
            }
            break;
        }
        case CMD_WAIT_UNTIL: {
            int value;

            value = (short)ScriptObject_ReadOperand(object, (word >> 16) & 0xff,
                (u16)object->pc[1]);
            if (!ScriptObject_Compare(object, (word >> 8) & 0xff, word & 0xff, value)) {
                stop = 1;
            } else {
                object->pc += 2;
            }
            break;
        }
        case CMD_JUMP_IF: {
            int value;
            u16 timeout;

            value = (short)ScriptObject_ReadOperand(object, (word >> 16) & 0xff,
                (u16)object->pc[1]);
            timeout = object->pc[1] >> 16;
            if (ScriptObject_Compare(object, (word >> 8) & 0xff, word & 0xff, value)) {
                object->pc = (u32 *)object->pc[2];
            } else if (object->timer < timeout) {
                stop = 1;
            } else {
                object->pc += 3;
            }
            break;
        }
        case CMD_ADD_EVENT:
            for (i = 0; i < SCRIPT_EVENTS; i++) {
                if (object->pc == object->events[i] || !object->events[i]) {
                    break;
                }
            }
            if (i < SCRIPT_EVENTS) {
                object->events[i] = object->pc;
            }
            object->pc += 3;
            break;
        case CMD_CLEAR_EVENTS:
            for (i = 0; i < SCRIPT_EVENTS; i++) {
                object->events[i] = 0;
            }
            object->pc++;
            break;
        case CMD_REPLACE:
            object->pc++;
            Script_ReplaceObjects(0, (u32 *)*object->pc);
            Script_SetRequestFlags(REQUEST_REPLACED);
            stop = 1;
            break;
        case CMD_REQUEST:
            switch (ScriptObject_ReadOperand(object, (word >> 16) & 0xff, (u16)word)) {
            case 0:
                Script_SetRequestFlags(REQUEST_CLOSE);
                break;
            case 1:
                Script_SetRequestFlags(REQUEST_PAUSE);
                break;
            case 2:
                Script_SetRequestFlags(REQUEST_START);
                break;
            }
            stop = 1;
            object->pc++;
            finished = 1;
            break;
        default:
            finished = 1;
            break;
        }
        if (object->pc != start) {
            object->timer = 0;
        }
    }
    return stop;
}
