#include "game/script_commands.h"

extern unsigned char data_020ce49c[];
extern u32 data_020ce4d0[];
extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[25];
} data_020ce420 = {
    SCRIPT_BEGIN,
    {
        { data_020ce420.commands0, OBJECT_3D },
        { data_020ce4d0, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_LOAD_MODEL(OPERAND_NUMBER, 0, data_020dcfc0),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
        SC_SET_TEXTURE(OPERAND_NUMBER, 0, 0x17000),
        SC_SET_PALETTE(OPERAND_NUMBER, 0, 0x0),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 10),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, data_020ce49c),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 16),
    },
};
