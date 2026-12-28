#include "game/script_commands.h"

extern unsigned char data_020d15f0[];
extern int data_020d1680;
extern u32 data_020d1684[];
extern u32 data_020d16a8[];
extern u32 data_020d16cc[];
extern u32 data_020d16f0[];
extern u32 data_020d1714[];
extern u32 data_020d1878[];
extern u32 data_020d189c[];
extern u32 data_020d18c0[];
extern u32 data_020d18e4[];
extern u32 data_020d1908[];
extern u32 data_020d1a7c[];
extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[16];
    u32 end;
    u32 commands0[15];
    u32 commands1[2];
    u32 commands2[9];
    u32 commands3[9];
    u32 commands4[9];
    u32 commands5[9];
    u32 commands6[9];
    u32 commands7[7];
    u32 commands8[10];
    u32 commands9[17];
    u32 commands10[13];
    u32 commands11[5];
} data_020d13a0 = {
    SCRIPT_BEGIN,
    {
        { data_020d13a0.commands0, OBJECT_EFFECT },
        { data_020d13a0.commands2, OBJECT_3D },
        { data_020d13a0.commands3, OBJECT_3D },
        { data_020d13a0.commands4, OBJECT_3D },
        { data_020d13a0.commands5, OBJECT_3D },
        { data_020d13a0.commands6, OBJECT_3D },
        { data_020d1684, OBJECT_3D },
        { data_020d16a8, OBJECT_3D },
        { data_020d16cc, OBJECT_3D },
        { data_020d16f0, OBJECT_3D },
        { data_020d1714, OBJECT_3D },
        { data_020d1878, OBJECT_3D },
        { data_020d189c, OBJECT_3D },
        { data_020d18c0, OBJECT_3D },
        { data_020d18e4, OBJECT_3D },
        { data_020d1908, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_WAIT(OPERAND_NUMBER, 180),
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, data_020d13a0.commands1),
        SC_WAIT(OPERAND_NUMBER, 45),
        SC_FADE_BRIGHTNESS_EFFECT(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
        SC_FADE_BRIGHTNESS_EFFECT(OPERAND_NUMBER, SC_BLOCK, 60, 16, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 15),
        SC_FADE_BRIGHTNESS_EFFECT(OPERAND_NUMBER, SC_BLOCK, 30, 0, 0, 0),
    },
    {
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
    },
    {
        SC_SET(34, 0),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, data_020d13a0.commands7),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 5, 0, data_020d13a0.commands7),
        SC_JUMP(data_020d1680),
    },
    {
        SC_SET(34, 1),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 1, 0, data_020d13a0.commands7),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 5, 0, data_020d13a0.commands7),
        SC_JUMP(data_020d1680),
    },
    {
        SC_SET(34, 2),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 2, 0, data_020d13a0.commands7),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 5, 0, data_020d13a0.commands7),
        SC_JUMP(data_020d1680),
    },
    {
        SC_SET(34, 3),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 3, 0, data_020d13a0.commands7),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 5, 0, data_020d13a0.commands7),
        SC_JUMP(data_020d1680),
    },
    {
        SC_SET(34, 4),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 4, 0, data_020d13a0.commands7),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 5, 0, data_020d13a0.commands7),
        SC_JUMP(data_020d1680),
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, data_020d13a0.commands8),
        SC_COPY(44, 34),
        SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 44, 15),
        SC_WAIT(OPERAND_VALUE, 44),
    },
    {
        SC_SET(35, 0),
        SC_SET(36, 122),
        SC_SET(37, 136),
        SC_SET(42, 12),
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, data_020d13a0.commands9),
        SC_CALL(data_020d1a7c),
        SC_SET(42, 6),
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 34, 0, 0, data_020d13a0.commands10),
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, data_020d13a0.commands10),
        SC_SET(46, 46),
        SC_LOAD_SHARED(OPERAND_VALUE, 46, data_020dcfc0, 0, -1),
        SC_FLAG9(OPERAND_NUMBER, 1),
        SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 4, 0),
        SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 5, 0),
        SC_JUMP(data_020d15f0),
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, data_020d13a0.commands11),
        SC_SET(46, 46),
        SC_LOAD_MODEL(OPERAND_VALUE, 46, data_020dcfc0),
        SC_FLAG9(OPERAND_NUMBER, 1),
        SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 4, 0),
        SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 5, 0),
        SC_JUMP(data_020d15f0),
    },
    {
        SC_SET(46, 45),
        SC_LOAD_MODEL(OPERAND_VALUE, 46, data_020dcfc0),
        SC_JUMP(data_020d15f0),
    },
};
