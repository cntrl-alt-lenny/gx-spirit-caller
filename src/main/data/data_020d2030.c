#include "game/script_commands.h"

extern unsigned char data_020d2080[];
extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[16];
} data_020d2030 = {
    SCRIPT_BEGIN,
    {
        { data_020d2030.commands0, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_LOAD_MODEL(OPERAND_NUMBER, 66, data_020dcfc0),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 1),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 11, 11, 11),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, data_020d2080),
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 64, 0),
    },
};
