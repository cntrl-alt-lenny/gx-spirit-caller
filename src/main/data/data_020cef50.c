#include "game/script_commands.h"

extern unsigned char data_020cefdc[];
extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[18];
    u32 commands1[11];
    u32 commands2[2];
} data_020cef50 = {
    SCRIPT_BEGIN,
    {
        { data_020cef50.commands0, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_LOAD_MODEL(OPERAND_NUMBER, 9, data_020dcfc0),
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 2, 0, data_020cef50.commands1),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 36),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 1),
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 64, 0, 0),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
        SC_BILLBOARD(OPERAND_NUMBER, 1),
        SC_JUMP(data_020cefdc),
    },
    {
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 1),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 11, 11, 11),
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 1, 0, data_020cef50.commands2),
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 64, 0),
    },
    {
        SC_JUMP(data_020cefdc),
    },
};
