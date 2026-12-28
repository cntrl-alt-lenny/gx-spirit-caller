#include "game/script_commands.h"

extern unsigned char data_020d0e18[];
extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[14];
} data_020d0dd0 = {
    SCRIPT_BEGIN,
    {
        { data_020d0dd0.commands0, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_LOAD_MODEL(OPERAND_NUMBER, 33, data_020dcfc0),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 12, 10),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, data_020d0e18),
        SC_SCALE(OPERAND_NUMBER, SC_ASYNC, 60, 16, 20, 16),
    },
};
