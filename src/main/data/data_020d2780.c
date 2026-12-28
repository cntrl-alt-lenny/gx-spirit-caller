#include "game/script_commands.h"

extern unsigned char data_020d28b8[];
extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[32];
    u32 commands1[17];
    u32 commands2[9];
    u32 commands3[12];
    u32 commands4[2];
    u32 commands5[2];
} data_020d2780 = {
    SCRIPT_BEGIN,
    {
        { data_020d2780.commands0, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_CALL(data_020d2780.commands2),
        SC_SET(46, 89),
        SC_CALL(data_020d2780.commands1),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 25, 0),
        SC_WAIT(OPERAND_NUMBER, 27),
        SC_UNLOAD_MODEL,
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
        SC_CALL(data_020d2780.commands3),
        SC_SET(41, 0),
        SC_SET(46, 90),
        SC_CALL(data_020d2780.commands1),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 25, 0),
        SC_WAIT(OPERAND_NUMBER, 27),
        SC_UNLOAD_MODEL,
        SC_STOP,
        SC_CALL(data_020d2780.commands2),
        SC_SET(46, 91),
        SC_CALL(data_020d2780.commands1),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 25, 0),
        SC_WAIT(OPERAND_NUMBER, 27),
        SC_UNLOAD_MODEL,
        SC_STOP,
    },
    {
        SC_LOAD_MODEL(OPERAND_VALUE, 46, data_020dcfc0),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 8),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 4),
        SC_SET(48, 0),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_ROTATE(OPERAND_VALUE, SC_BLOCK, 0, 48, 41, 48),
        SC_SCALE(OPERAND_VALUE, SC_BLOCK, 0, 42, 42, 42),
        SC_RETURN,
    },
    {
        SC_COPY(41, 45),
        SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 41, 256),
        SC_CALCULATE(OPERAND_NUMBER, SC_AND, 41, 255),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 41, -1),
        SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 41, -12),
    },
    {
        SC_SET(42, 6),
        SC_CALCULATE(OPERAND_NUMBER, SC_AND, 45, 255),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, data_020d2780.commands4),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 1, 0, data_020d2780.commands5),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 2, 0, data_020d28b8),
    },
    {
        SC_SET(42, 6),
        SC_RETURN,
    },
    {
        SC_SET(42, 12),
        SC_RETURN,
    },
};
