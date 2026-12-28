#include "game/script_commands.h"

extern int data_020ce880;
extern u32 data_020ce884[];
extern u32 data_020ce924[];
extern u32 data_020cecc0[];
extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[5];
    u32 end;
    u32 commands0[7];
    u32 commands1[4];
    u32 commands2[20];
    u32 commands3[7];
    u32 commands4[4];
    u32 commands5[28];
    u32 commands6[6];
    u32 commands7[5];
    u32 commands8[7];
    u32 commands9[10];
    u32 commands10[7];
    u32 commands11[10];
    u32 commands12[8];
    u32 commands13[5];
} data_020ce650 = {
    SCRIPT_BEGIN,
    {
        { data_020ce650.commands0, OBJECT_3D },
        { data_020ce650.commands3, OBJECT_3D },
        { data_020ce924, OBJECT_3D },
        { data_020cecc0, OBJECT_3D },
        { data_020ce884, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 0, 0, data_020ce650.commands1),
        SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 20, 1),
        SC_JUMP(data_020ce650.commands2),
    },
    {
        SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 20, 2),
        SC_JUMP(data_020ce650.commands2),
    },
    {
        SC_WAIT(OPERAND_NUMBER, 30),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 36),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 8),
        SC_LOAD_MODEL(OPERAND_NUMBER, 3, data_020dcfc0),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 18, 18, 18),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 30, 0),
        SC_WAIT(OPERAND_NUMBER, 145),
        SC_UNLOAD_MODEL,
        SC_WAIT(OPERAND_NUMBER, 3),
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 0, 0, data_020ce650.commands4),
        SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 20, 1),
        SC_JUMP(data_020ce650.commands5),
    },
    {
        SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 20, 2),
        SC_JUMP(data_020ce650.commands5),
    },
    {
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 36),
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_LOAD_MODEL(OPERAND_NUMBER, 4, data_020dcfc0),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 18, 18, 18),
        SC_BILLBOARD(OPERAND_NUMBER, 1),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 2, 0, 0),
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 0, 0, data_020ce650.commands6),
        SC_SET_TEXTURE(OPERAND_NUMBER, 0, 0x14000),
        SC_SET_PALETTE(OPERAND_NUMBER, 0, 0xd600),
        SC_JUMP(data_020ce650.commands7),
    },
    {
        SC_SET_TEXTURE(OPERAND_NUMBER, 0, 0x13000),
        SC_SET_PALETTE(OPERAND_NUMBER, 0, 0xc100),
        SC_JUMP(data_020ce650.commands7),
    },
    {
        SC_COPY(50, 35),
        SC_COPY(51, 36),
        SC_COPY(52, 37),
        SC_JUMP(data_020ce650.commands8),
    },
    {
        SC_COPY(51, 36),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 51, 2),
        SC_MOVE(OPERAND_VALUE, SC_ASYNC, 60, 50, 51, 52),
        SC_SET(48, 0),
    },
    {
        SC_CALL(data_020ce650.commands12),
        SC_WAIT(OPERAND_NUMBER, 1),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 48, 1),
        SC_JUMP_IF(OPERAND_NUMBER, SC_GT, 48, 60, 0, data_020ce650.commands10),
        SC_JUMP(data_020ce650.commands9),
    },
    {
        SC_COPY(51, 36),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 51, -2),
        SC_MOVE(OPERAND_VALUE, SC_ASYNC, 60, 50, 51, 52),
        SC_SET(48, 0),
    },
    {
        SC_CALL(data_020ce650.commands12),
        SC_WAIT(OPERAND_NUMBER, 1),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 48, 1),
        SC_JUMP_IF(OPERAND_NUMBER, SC_GT, 48, 60, 0, data_020ce650.commands8),
        SC_JUMP(data_020ce650.commands11),
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 0, 0, data_020ce650.commands13),
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 20, 1, 0, data_020ce880),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 20, 2, 0, data_020ce880),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
    },
};
