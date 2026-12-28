#include "game/script_commands.h"

extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[20];
} data_020d5c90 = {
    SCRIPT_BEGIN,
    {
        { data_020d5c90.commands0, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_LOAD_MODEL(OPERAND_NUMBER, 144, data_020dcfc0),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, -40),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, -8, 0),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 11, 11, 11),
        SC_BILLBOARD(OPERAND_NUMBER, 1),
        SC_WAIT(OPERAND_NUMBER, 90),
        SC_UNLOAD_MODEL,
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
        0, 0,
    },
};
