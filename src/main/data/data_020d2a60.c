#include "game/script_commands.h"

extern unsigned char data_020d2b68[];
extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[32];
    u32 commands1[26];
    u32 commands2[2];
    u32 commands3[2];
} data_020d2a60 = {
    SCRIPT_BEGIN,
    {
        { data_020d2a60.commands0, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_CALL(data_020d2a60.commands1),
        SC_LOAD_MODEL(OPERAND_NUMBER, 93, data_020dcfc0),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 16),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 4),
        SC_SET(48, 0),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_ROTATE(OPERAND_VALUE, SC_BLOCK, 0, 48, 48, 41),
        SC_SCALE(OPERAND_VALUE, SC_BLOCK, 0, 42, 42, 42),
        SC_ENABLE_MATERIALS(OPERAND_NUMBER, OPERAND_NUMBER, 0, 0),
        SC_ENABLE_MATERIALS(OPERAND_NUMBER, OPERAND_NUMBER, 1, 0),
        SC_ENABLE_MATERIALS(OPERAND_NUMBER, OPERAND_NUMBER, 2, 0),
        SC_ENABLE_MATERIALS(OPERAND_NUMBER, OPERAND_NUMBER, 3, 0),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 19, 0),
        SC_WAIT(OPERAND_NUMBER, 32),
        SC_UNLOAD_MODEL,
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
    },
    {
        SC_COPY(41, 45),
        SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 41, 256),
        SC_CALCULATE(OPERAND_NUMBER, SC_AND, 41, 255),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 41, -1),
        SC_COPY(48, 41),
        SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 48, -4),
        SC_CALCULATE(OPERAND_VALUE, SC_ADD, 35, 48),
        SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 41, 4),
        SC_SET(42, 6),
        SC_CALCULATE(OPERAND_NUMBER, SC_AND, 45, 255),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, data_020d2a60.commands2),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 1, 0, data_020d2a60.commands3),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 2, 0, data_020d2b68),
    },
    {
        SC_SET(42, 6),
        SC_RETURN,
    },
    {
        SC_SET(42, 8),
        SC_RETURN,
    },
};
