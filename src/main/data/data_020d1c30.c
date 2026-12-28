#include "game/script_commands.h"

extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[5];
    u32 commands1[15];
} data_020d1c30 = {
    SCRIPT_BEGIN,
    {
        { data_020d1c30.commands0, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_SET(24, 61),
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 0, 0, data_020d1c30.commands1),
        SC_SET(24, 62),
    },
    {
        SC_LOAD_MODEL(OPERAND_VALUE, 24, data_020dcfc0),
        SC_SET_POSITION(OPERAND_NUMBER, 0, 96, 160),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 2, 2, 2),
        SC_BILLBOARD(OPERAND_NUMBER, 1),
        SC_WAIT(OPERAND_NUMBER, 150),
        SC_UNLOAD_MODEL,
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
        0, 0,
    },
};
