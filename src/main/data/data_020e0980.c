#include "game/script_assets.h"
#include "game/script_commands.h"

extern unsigned char data_020e0d24[];

struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[23];
    u32 commands1[22];
    u32 commands2[14];
    u32 commands3[8];
    u32 commands4[8];
    u32 commands5[8];
    u32 commands6[8];
    u32 commands7[7];
    u32 commands8[11];
    u32 commands9[8];
    u32 commands10[8];
    u32 commands11[7];
    u32 commands12[4];
    u32 commands13[16];
    u32 commands14[8];
    u32 commands15[8];
    u32 commands16[8];
    u32 commands17[8];
    u32 commands18[7];
    u32 commands19[13];
    u32 commands20[8];
    u32 commands21[8];
    u32 commands22[7];
} data_020e0980 = {
    SCRIPT_BEGIN,
    {
        { data_020e0980.commands0, OBJECT_3D },
        { data_020e0980.commands1, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_SET(34, 67),
        SC_SET_MESH_AT(OPERAND_NUMBER, 3, data_020cdd30.entries, 0x5800, 0x0),
        SC_FILE_PATH(OPERAND_VALUE, 34),
        SC_HIDE_WHILE_BUSY(OPERAND_NUMBER, 1, -1),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_MOVE(OPERAND_VALUE, SC_ASYNC, 8, 38, 39, 40),
        SC_CALL(data_020e0980.commands2),
        SC_WAIT(OPERAND_NUMBER, 4),
        SC_CALL(data_020e0980.commands13),
        SC_WAIT(OPERAND_NUMBER, 4),
        SC_UNLOAD_MODEL,
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
    },
    {
        SC_SET(34, 68),
        SC_SET_MESH_AT(OPERAND_NUMBER, 3, data_020cdd30.entries, 0x5c00, 0x0),
        SC_FILE_PATH(OPERAND_VALUE, 34),
        SC_HIDE_WHILE_BUSY(OPERAND_NUMBER, 1, -1),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_MOVE(OPERAND_VALUE, SC_ASYNC, 8, 38, 39, 40),
        SC_CALL(data_020e0980.commands2),
        SC_WAIT(OPERAND_NUMBER, 4),
        SC_CALL(data_020e0980.commands13),
        SC_WAIT(OPERAND_NUMBER, 4),
        SC_UNLOAD_MODEL,
        SC_STOP,
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 45, 4, 0, data_020e0980.commands8),
        SC_SET_VERTICES(OPERAND_NUMBER, 10, data_020cdd30.entries),
        SC_BILLBOARD(OPERAND_NUMBER, 0),
        SC_COPY(24, 45),
        SC_CALCULATE(OPERAND_NUMBER, SC_AND, 24, 3),
        SC_BRANCH(SC_BRANCH_JUMP, 24, 4),
        SC_ADDRESS(data_020e0980.commands3),
        SC_ADDRESS(data_020e0980.commands4),
        SC_ADDRESS(data_020e0980.commands5),
        SC_ADDRESS(data_020e0980.commands6),
    },
    {
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 128),
        SC_SET(50, 64),
        SC_SET(51, -128),
        SC_SET(52, 0),
        SC_JUMP(data_020e0980.commands7),
    },
    {
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 128, -64, 0),
        SC_SET(50, 64),
        SC_SET(51, -64),
        SC_SET(52, 0),
        SC_JUMP(data_020e0980.commands7),
    },
    {
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
        SC_SET(50, -64),
        SC_SET(51, 0),
        SC_SET(52, 0),
        SC_JUMP(data_020e0980.commands7),
    },
    {
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 64, 0),
        SC_SET(50, -64),
        SC_SET(51, 64),
        SC_SET(52, 0),
        SC_JUMP(data_020e0980.commands7),
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 34, 67, 0, data_020e0980.commands12),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 52, 128),
        SC_JUMP(data_020e0980.commands12),
    },
    {
        SC_SET_VERTICES(OPERAND_NUMBER, 10, data_020cdd30.entries),
        SC_BILLBOARD(OPERAND_NUMBER, 1),
        SC_COPY(24, 45),
        SC_CALCULATE(OPERAND_NUMBER, SC_AND, 24, 3),
        SC_BRANCH(SC_BRANCH_JUMP, 24, 4),
        SC_ADDRESS(data_020e0980.commands9),
        SC_ADDRESS(data_020e0980.commands9),
        SC_ADDRESS(data_020e0980.commands10),
        SC_ADDRESS(data_020e0980.commands10),
    },
    {
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 128, 0),
        SC_SET(50, 0),
        SC_SET(51, 128),
        SC_SET(52, 0),
        SC_JUMP(data_020e0980.commands11),
    },
    {
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
        SC_SET(50, 0),
        SC_SET(51, 0),
        SC_SET(52, 0),
        SC_JUMP(data_020e0980.commands11),
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 34, 67, 0, data_020e0980.commands12),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 51, 128),
        SC_JUMP(data_020e0980.commands12),
    },
    {
        SC_ROTATE(OPERAND_VALUE, SC_BLOCK, 0, 50, 51, 52),
        SC_RETURN,
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 45, 64, 0, data_020e0980.commands19),
        SC_SET_VERTICES(OPERAND_NUMBER, 10, data_020cdd30.entries),
        SC_BILLBOARD(OPERAND_NUMBER, 0),
        SC_COPY(24, 45),
        SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 24, 16),
        SC_CALCULATE(OPERAND_NUMBER, SC_AND, 24, 3),
        SC_BRANCH(SC_BRANCH_JUMP, 24, 4),
        SC_ADDRESS(data_020e0980.commands14),
        SC_ADDRESS(data_020e0980.commands15),
        SC_ADDRESS(data_020e0980.commands16),
        SC_ADDRESS(data_020e0980.commands17),
    },
    {
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 128),
        SC_SET(50, 64),
        SC_SET(51, -128),
        SC_SET(52, 0),
        SC_JUMP(data_020e0980.commands18),
    },
    {
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 128, -64, 0),
        SC_SET(50, 64),
        SC_SET(51, -64),
        SC_SET(52, 0),
        SC_JUMP(data_020e0980.commands18),
    },
    {
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
        SC_SET(50, -64),
        SC_SET(51, 0),
        SC_SET(52, 0),
        SC_JUMP(data_020e0980.commands18),
    },
    {
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 64, 0),
        SC_SET(50, -64),
        SC_SET(51, 64),
        SC_SET(52, 0),
        SC_JUMP(data_020e0980.commands18),
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 34, 67, 0, data_020e0d24),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 52, 128),
        SC_JUMP(data_020e0d24),
    },
    {
        SC_SET_VERTICES(OPERAND_NUMBER, 10, data_020cdd30.entries),
        SC_BILLBOARD(OPERAND_NUMBER, 1),
        SC_COPY(24, 45),
        SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 24, 16),
        SC_CALCULATE(OPERAND_NUMBER, SC_AND, 24, 3),
        SC_BRANCH(SC_BRANCH_JUMP, 24, 4),
        SC_ADDRESS(data_020e0980.commands20),
        SC_ADDRESS(data_020e0980.commands20),
        SC_ADDRESS(data_020e0980.commands21),
        SC_ADDRESS(data_020e0980.commands21),
    },
    {
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 128, 0),
        SC_SET(50, 0),
        SC_SET(51, 128),
        SC_SET(52, 0),
        SC_JUMP(data_020e0980.commands22),
    },
    {
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
        SC_SET(50, 0),
        SC_SET(51, 0),
        SC_SET(52, 0),
        SC_JUMP(data_020e0980.commands22),
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 34, 67, 0, data_020e0d24),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 51, 128),
        SC_JUMP(data_020e0d24),
    },
};
