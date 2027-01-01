/* Runs the script up to its next command, or to its end. */
#include "../game/ov000_story.h"

CommandName gOv000_CommandNames[COMMANDS] = {
    { "", 0 },
    { "DrawText", 2 },
    { "WaitText", 0 },
    { "BustupSet", 2 },
    { "BustupExp", 2 },
    { "BustupMove", 4 },
    { "WaitMove", 1 },
    { "Name", 2 },
    { "NameIdx", 2 },
    { "Select", 3 },
    { "WaitSelect", 0 },
    { "GetSelResult", 0 },
    { "AddTime", 1 },
    { "SetTimeMin", 1 },
    { "GotoNextDay", 0 },
    { "GetTime", 0 },
    { "SaveGame", 0 },
    { "SetFold", 1 },
    { "GetWriteError", 0 },
    { "GameHalt", 0 },
    { "SetDuelType", 4 },
    { "SetBg", 3 },
    { "SetBgImm", 3 },
    { "SetBgNow", 0 },
    { "SetBgRoomBtm", 0 },
    { "WaitBg", 0 },
    { "GetBgNum", 0 },
    { "RetBg", 0 },
    { "Wipe", 2 },
    { "WaitWipe", 0 },
    { "Window", 1 },
    { "WinWait", 0 },
    { "PlayBGM", 1 },
    { "StopBGM", 0 },
    { "PlaySE", 1 },
    { "StopSE", 1 },
    { "PlayLastBGM", 0 },
    { "PlayFirstBGM", 0 },
    { "SetFlag", 2 },
    { "GetFlag", 1 },
    { "SetBright", 3 },
    { "SetBlend", 3 },
    { "SetBrightWait", 0 },
    { "MoveToStructure", 1 },
    { "WaitMoveToStructure", 0 },
    { "SetNextMode", 1 },
    { "WaitTime", 1 },
    { "WinWave", 2 },
    { "StopMapBGM", 0 },
    { "SetBlackRoom", 1 },
    { "InitTarget", 0 },
    { "MapWarp", 3 },
    { "GetFirstSpirit", 0 },
    { "StopMapWin", 1 },
};

void Ov000_StepScript(void) {
    Instruction *code = gOv000_Script_StateFromWorkBase.state.code;
    int sp = gOv000_Script_StateFromWorkBase.state.sp;
    int pc = gOv000_Script_StateFromWorkBase.state.pc;
    Script *script = &gOv000_Script;
    int *stack = script->stack;
    int *bases = gOv000_LevelBases;
    Instruction instruction;

    if (gOv000_Script_StateFromWorkBase.state.waitTime) {
        script->state.waitTime--;
        return;
    }
    do {
        instruction = code[pc++];
        switch (instruction.op) {
        case OP_PUSH:
            stack[sp++] = instruction.a;
            break;
        case OP_LOAD:
            stack[sp++] = stack[instruction.b + bases[instruction.a]];
            break;
        case OP_STORE:
            stack[instruction.b + bases[instruction.a]] = stack[--sp];
            break;
        case OP_CALL: {
            int level = instruction.a + 1;
            stack[sp] = bases[level];
            stack[sp + 1] = pc;
            bases[level] = sp;
            pc = instruction.b;
            break;
        }
        case OP_COMMAND:
            if (gOv000_Commands[instruction.b]) {
                if (gOv000_Commands[instruction.b](
                        &stack[sp - gOv000_CommandNames[instruction.b].argumentCount])) {
                    sp -= gOv000_CommandNames[instruction.b].argumentCount;
                } else {
                    pc--;
                }
                goto saveScriptState;
            }
            break;
        case OP_FUNCTION:
            if (gOv000_Commands[instruction.b]) {
                int result = gOv000_Commands[instruction.b](
                    &stack[sp - gOv000_CommandNames[instruction.b].argumentCount]);
                sp -= gOv000_CommandNames[instruction.b].argumentCount;
                stack[sp++] = result;
            } else {
                stack[sp++] = 0;
            }
            break;
        case OP_RETURN: {
            int result = stack[sp - 1];
            sp = bases[instruction.a];
            bases[instruction.a] = stack[sp];
            pc = stack[sp + 1];
            sp -= instruction.b;
            stack[sp++] = result;
            if (!pc) {
                script->state.isDone = 1;
            }
            break;
        }
        case OP_RESERVE:
            sp += instruction.a;
            break;
        case OP_JUMP:
            pc = instruction.a;
            break;
        case OP_JUMP_IF_0:
            if (!stack[--sp]) {
                pc = instruction.a;
            }
            break;
        case OP_OPERATE:
            switch (instruction.a) {
            case OPERATE_NEGATE:
                stack[sp - 1] = -stack[sp - 1];
                break;
            case OPERATE_ADD:
                sp--;
                stack[sp - 1] += stack[sp];
                break;
            case OPERATE_SUBTRACT:
                sp--;
                stack[sp - 1] -= stack[sp];
                break;
            case OPERATE_MULTIPLY:
                sp--;
                stack[sp - 1] *= stack[sp];
                break;
            case OPERATE_DIVIDE:
                sp--;
                stack[sp - 1] /= stack[sp];
                break;
            case OPERATE_ODD:
                stack[sp - 1] &= 1;
                break;
            case OPERATE_EQUAL:
                sp--;
                stack[sp - 1] = stack[sp - 1] == stack[sp];
                break;
            case OPERATE_LESS:
                sp--;
                stack[sp - 1] = stack[sp - 1] < stack[sp];
                break;
            case OPERATE_GREATER:
                sp--;
                stack[sp - 1] = stack[sp - 1] > stack[sp];
                break;
            case OPERATE_UNEQUAL:
                sp--;
                stack[sp - 1] = stack[sp - 1] != stack[sp];
                break;
            case OPERATE_NOT_GREATER:
                sp--;
                stack[sp - 1] = stack[sp - 1] <= stack[sp];
                break;
            case OPERATE_NOT_LESS:
                sp--;
                stack[sp - 1] = stack[sp - 1] >= stack[sp];
                break;
            case OPERATE_NOTHING_12:
            case OPERATE_NOTHING_13:
                break;
            case OPERATE_REST:
                goto saveScriptState;
            case OPERATE_DROP_AND_REST:
                sp--;
                goto saveScriptState;
            case OPERATE_DROP:
                sp--;
                break;
            default:
                goto saveScriptState;
            }
            break;
        }
    } while (pc);
saveScriptState:
    script->state.sp = sp;
    script->state.pc = pc;
}
