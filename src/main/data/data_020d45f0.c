#include "game/script_commands.h"

extern unsigned char data_020d4640[];
extern u32 data_020d4658[];
extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[14];
} data_020d45f0 = {
    SCRIPT_BEGIN,
    {
        { data_020d45f0.commands0, OBJECT_3D },
        { data_020d4658, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_LOAD_MODEL(OPERAND_NUMBER, 121, data_020dcfc0),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 1, 0, data_020d4640),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 12, 12, 12),
    },
};
