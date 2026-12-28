#include "game/script_commands.h"

extern ScriptModelData data_020e0668[];

struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[18];
    u32 commands1[4];
    u32 commands2[4];
    u32 commands3[4];
    u32 commands4[4];
    u32 commands5[4];
    u32 commands6[12];
    u32 commands7[6];
    u32 commands8[12];
    u32 commands9[8];
} data_020d6880 = {
    SCRIPT_BEGIN,
    {
        { data_020d6880.commands0, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_COPY(46, 45),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 4, 1, 0, data_020d6880.commands1),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 4, 2, 0, data_020d6880.commands2),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 4, 3, 0, data_020d6880.commands3),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 4, 4, 0, data_020d6880.commands4),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 4, 5, 0, data_020d6880.commands5),
        SC_JUMP(data_020d6880.commands8),
    },
    {
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 46, 3),
        SC_JUMP(data_020d6880.commands6),
    },
    {
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 46, 6),
        SC_JUMP(data_020d6880.commands6),
    },
    {
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 46, 9),
        SC_JUMP(data_020d6880.commands6),
    },
    {
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 46, 12),
        SC_JUMP(data_020d6880.commands6),
    },
    {
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 46, 15),
        SC_JUMP(data_020d6880.commands6),
    },
    {
        SC_LOAD_MODEL(OPERAND_VALUE, 46, data_020e0668),
        SC_SET_POSITION(OPERAND_NUMBER, 0, 96, 156),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 8, 8, 8),
        SC_BILLBOARD(OPERAND_NUMBER, 1),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 30),
    },
    {
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 30, 0),
        SC_WAIT(OPERAND_NUMBER, 200),
        SC_JUMP(data_020d6880.commands7),
        SC_STOP,
    },
    {
        SC_LOAD_MODEL(OPERAND_VALUE, 46, data_020e0668),
        SC_SET_POSITION(OPERAND_NUMBER, 0, 100, 168),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
        SC_BILLBOARD(OPERAND_NUMBER, 1),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 30),
    },
    {
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 30, 0),
        SC_WAIT(OPERAND_NUMBER, 200),
        SC_JUMP(data_020d6880.commands9),
        SC_STOP,
        0, 0,
    },
};
