#include "game/script_commands.h"

extern int data_020d3414;
extern u32 data_020d3418[];
extern u32 data_020d3458[];
extern u32 data_020d363c[];
extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[5];
    u32 end;
    u32 commands0[7];
    u32 commands1[4];
    u32 commands2[3];
    u32 commands3[7];
    u32 commands4[4];
    u32 commands5[34];
    u32 commands6[6];
    u32 commands7[9];
    u32 commands8[7];
    u32 commands9[10];
    u32 commands10[7];
    u32 commands11[10];
    u32 commands12[8];
    u32 commands13[5];
} data_020d3200 = {
    SCRIPT_BEGIN,
    {
        { data_020d3200.commands0, OBJECT_3D },
        { data_020d3200.commands3, OBJECT_3D },
        { data_020d3458, OBJECT_3D },
        { data_020d363c, OBJECT_3D },
        { data_020d3418, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 0, 0, data_020d3200.commands1),
        SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 20, 1),
        SC_JUMP(data_020d3200.commands2),
    },
    {
        SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 20, 2),
        SC_JUMP(data_020d3200.commands2),
    },
    {
        SC_WAIT(OPERAND_NUMBER, 60),
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 0, 0, data_020d3200.commands4),
        SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 20, 1),
        SC_JUMP(data_020d3200.commands5),
    },
    {
        SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 20, 2),
        SC_JUMP(data_020d3200.commands5),
    },
    {
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 36),
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 1, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 1, 1),
        SC_LOAD_MODEL(OPERAND_NUMBER, 106, data_020dcfc0),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 16, 16, 16),
        SC_BILLBOARD(OPERAND_NUMBER, 1),
        SC_HIDE_WHILE_BUSY(OPERAND_NUMBER, 1, 3),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 6, 0),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 2, 6, 0),
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 0, 0, data_020d3200.commands6),
        SC_SET_TEXTURE(OPERAND_NUMBER, 1, 0x14000),
        SC_SET_PALETTE(OPERAND_NUMBER, 1, 0xd600),
        SC_JUMP(data_020d3200.commands7),
    },
    {
        SC_SET_TEXTURE(OPERAND_NUMBER, 1, 0x13000),
        SC_SET_PALETTE(OPERAND_NUMBER, 1, 0xc100),
        SC_JUMP(data_020d3200.commands7),
    },
    {
        SC_SET_TEXTURE(OPERAND_NUMBER, 0, 0x15000),
        SC_SET_PALETTE(OPERAND_NUMBER, 0, 0xeb00),
        SC_COPY(50, 35),
        SC_COPY(51, 36),
        SC_COPY(52, 37),
        SC_JUMP(data_020d3200.commands8),
    },
    {
        SC_COPY(51, 36),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 51, 2),
        SC_MOVE(OPERAND_VALUE, SC_ASYNC, 60, 50, 51, 52),
        SC_SET(48, 0),
    },
    {
        SC_CALL(data_020d3200.commands12),
        SC_WAIT(OPERAND_NUMBER, 1),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 48, 1),
        SC_JUMP_IF(OPERAND_NUMBER, SC_GT, 48, 60, 0, data_020d3200.commands10),
        SC_JUMP(data_020d3200.commands9),
    },
    {
        SC_COPY(51, 36),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 51, -2),
        SC_MOVE(OPERAND_VALUE, SC_ASYNC, 60, 50, 51, 52),
        SC_SET(48, 0),
    },
    {
        SC_CALL(data_020d3200.commands12),
        SC_WAIT(OPERAND_NUMBER, 1),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 48, 1),
        SC_JUMP_IF(OPERAND_NUMBER, SC_GT, 48, 60, 0, data_020d3200.commands8),
        SC_JUMP(data_020d3200.commands11),
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 0, 0, data_020d3200.commands13),
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 20, 1, 0, data_020d3414),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 20, 2, 0, data_020d3414),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
    },
};
