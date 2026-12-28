#include "game/script_commands.h"

extern unsigned char data_020d2cd0[];
extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[20];
    u32 commands1[12];
    u32 commands2[2];
    u32 commands3[2];
} data_020d2c30 = {
    SCRIPT_BEGIN,
    {
        { data_020d2c30.commands0, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_CALL(data_020d2c30.commands1),
        SC_LOAD_MODEL(OPERAND_NUMBER, 95, data_020dcfc0),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 41),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 4),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_VALUE, SC_BLOCK, 0, 42, 42, 42),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 10, 0),
        SC_WAIT(OPERAND_NUMBER, 40),
        SC_UNLOAD_MODEL,
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
    },
    {
        SC_SET(42, 6),
        SC_CALCULATE(OPERAND_NUMBER, SC_AND, 45, 255),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, data_020d2c30.commands2),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 1, 0, data_020d2c30.commands3),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 2, 0, data_020d2cd0),
    },
    {
        SC_SET(42, 6),
        SC_RETURN,
    },
    {
        SC_SET(42, 11),
        SC_RETURN,
    },
};
