#include "game/script_commands.h"

extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[21];
    u32 commands1[13];
    u32 commands2[3];
    u32 commands3[3];
    u32 commands4[4];
} data_020d2280 = {
    SCRIPT_BEGIN,
    {
        { data_020d2280.commands0, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_CALL(data_020d2280.commands1),
        SC_LOAD_MODEL(OPERAND_VALUE, 46, data_020dcfc0),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 41),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 4),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SET(48, 3),
        SC_SCALE(OPERAND_VALUE, SC_BLOCK, 0, 42, 42, 48),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 16, 0),
        SC_WAIT(OPERAND_NUMBER, 30),
        SC_UNLOAD_MODEL,
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
    },
    {
        SC_SET(46, 73),
        SC_SET(42, 9),
        SC_CALCULATE(OPERAND_NUMBER, SC_AND, 45, 255),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, data_020d2280.commands2),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 1, 0, data_020d2280.commands3),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 2, 0, data_020d2280.commands4),
    },
    {
        SC_SET(46, 76),
        SC_SET(42, 10),
        SC_RETURN,
    },
    {
        SC_SET(46, 75),
        SC_SET(42, 12),
        SC_RETURN,
    },
    {
        SC_SET(46, 74),
        SC_SET(42, 14),
        SC_RETURN,
        0,
    },
};
