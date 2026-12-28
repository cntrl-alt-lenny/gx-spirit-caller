#include "game/script_commands.h"

extern int data_020d640c;
extern unsigned char data_020d6410[];
extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[26];
    u32 commands1[23];
} data_020d6330 = {
    SCRIPT_BEGIN,
    {
        { data_020d6330.commands0, OBJECT_3D },
        { data_020d6410, OBJECT_EFFECT },
    },
    SCRIPT_END,
    {
        SC_WAIT(OPERAND_NUMBER, 30),
        SC_LOAD_MODEL(OPERAND_NUMBER, 147, data_020dcfc0),
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 28, 0, 0, data_020d6330.commands1),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 30, 0),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, -160),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 160),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 3, 3, 3),
        SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
        SC_FADE(OPERAND_NUMBER, SC_BLOCK, 15, 31, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 250),
        SC_UNLOAD_MODEL,
    },
    {
        SC_STOP,
        SC_WAIT(OPERAND_NUMBER, 40),
        SC_LOAD_MODEL(OPERAND_NUMBER, 148, data_020dcfc0),
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 28, 0, 0, data_020d640c),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 40, 0),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 72),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 48),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 6, 6, 6),
        SC_BILLBOARD(OPERAND_NUMBER, 1),
        SC_DEPTH_UPDATE(OPERAND_NUMBER, 1),
        SC_WAIT(OPERAND_NUMBER, 32),
        SC_UNLOAD_MODEL,
    },
};
