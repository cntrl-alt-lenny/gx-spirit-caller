#include "game/script_commands.h"

extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[21];
    u32 commands1[12];
    u32 commands2[2];
    u32 commands3[2];
    u32 commands4[3];
} data_020d2340 = {
    SCRIPT_BEGIN,
    {
        { data_020d2340.commands0, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_CALL(data_020d2340.commands1),
        SC_LOAD_MODEL(OPERAND_NUMBER, 77, data_020dcfc0),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 41),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 4),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SET(48, 3),
        SC_SCALE(OPERAND_VALUE, SC_BLOCK, 0, 42, 42, 48),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 23, 0),
        SC_WAIT(OPERAND_NUMBER, 15),
        SC_UNLOAD_MODEL,
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
    },
    {
        SC_SET(42, 8),
        SC_CALCULATE(OPERAND_NUMBER, SC_AND, 45, 255),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, data_020d2340.commands2),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 1, 0, data_020d2340.commands3),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 2, 0, data_020d2340.commands4),
    },
    {
        SC_SET(42, 8),
        SC_RETURN,
    },
    {
        SC_SET(42, 13),
        SC_RETURN,
    },
    {
        SC_SET(42, 17),
        SC_RETURN,
        0,
    },
};
