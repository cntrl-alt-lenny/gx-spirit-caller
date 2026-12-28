#include "game/script_commands.h"

extern unsigned char data_020d26b0[];
extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[20];
    u32 commands1[12];
    u32 commands2[2];
    u32 commands3[2];
} data_020d2610 = {
    SCRIPT_BEGIN,
    {
        { data_020d2610.commands0, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_CALL(data_020d2610.commands1),
        SC_LOAD_MODEL(OPERAND_VALUE, 46, data_020dcfc0),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 41),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 4),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 12, 12, 3),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 14, 0),
        SC_WAIT(OPERAND_NUMBER, 22),
        SC_UNLOAD_MODEL,
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
    },
    {
        SC_SET(46, 81),
        SC_CALCULATE(OPERAND_NUMBER, SC_AND, 45, 255),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, data_020d2610.commands2),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 1, 0, data_020d2610.commands3),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 2, 0, data_020d26b0),
    },
    {
        SC_SET(46, 84),
        SC_RETURN,
    },
    {
        SC_SET(46, 83),
        SC_RETURN,
    },
};
