#include "game/script_commands.h"

extern unsigned char data_020d4544[];
extern u32 data_020d4554[];
extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[15];
} data_020d44f0 = {
    SCRIPT_BEGIN,
    {
        { data_020d44f0.commands0, OBJECT_3D },
        { data_020d4554, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_WAIT(OPERAND_NUMBER, 50),
        SC_LOAD_MODEL(OPERAND_NUMBER, 119, data_020dcfc0),
        SC_SET_POSITION(OPERAND_VALUE, 38, 39, 40),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, data_020d4544),
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 64, 0),
    },
};
