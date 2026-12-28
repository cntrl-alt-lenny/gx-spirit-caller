#include "game/script_commands.h"

extern int data_020d6858;
extern u32 data_020d685c[];
extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[7];
    u32 end;
    u32 commands0[3];
    u32 commands1[7];
    u32 commands2[7];
    u32 commands3[7];
    u32 commands4[7];
    u32 commands5[7];
    u32 commands6[32];
    u32 commands7[28];
} data_020d6690 = {
    SCRIPT_BEGIN,
    {
        { data_020d6690.commands0, OBJECT_3D },
        { data_020d6690.commands1, OBJECT_3D },
        { data_020d6690.commands2, OBJECT_3D },
        { data_020d6690.commands3, OBJECT_3D },
        { data_020d6690.commands4, OBJECT_3D },
        { data_020d6690.commands5, OBJECT_3D },
        { data_020d685c, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_WAIT(OPERAND_NUMBER, 60),
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 1, 0, data_020d6858),
        SC_SET(48, -2),
        SC_CALL(data_020d6690.commands6),
        SC_STOP,
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 2, 0, data_020d6858),
        SC_SET(48, -1),
        SC_CALL(data_020d6690.commands6),
        SC_STOP,
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 4, 0, data_020d6858),
        SC_SET(48, 0),
        SC_CALL(data_020d6690.commands6),
        SC_STOP,
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 8, 0, data_020d6858),
        SC_SET(48, 1),
        SC_CALL(data_020d6690.commands6),
        SC_STOP,
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 16, 0, data_020d6858),
        SC_SET(48, 2),
        SC_CALL(data_020d6690.commands6),
        SC_STOP,
    },
    {
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 1, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 1, 1),
        SC_LOAD_MODEL(OPERAND_NUMBER, 2, data_020dcfc0),
        SC_SET_TEXTURE(OPERAND_NUMBER, 1, 0x17000),
        SC_SET_PALETTE(OPERAND_NUMBER, 1, 0x0),
        SC_SET_TEXTURE(OPERAND_NUMBER, 0, 0x17000),
        SC_SET_PALETTE(OPERAND_NUMBER, 0, 0x0),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, -64, 64, 0),
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 256, 0, data_020d6690.commands7),
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, -64, -64, 0),
        SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 48, -1),
    },
    {
        SC_COPY(24, 48),
        SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 24, 70),
        SC_CALCULATE(OPERAND_VALUE, SC_ADD, 35, 24),
        SC_COPY(38, 35),
        SC_COPY(39, 36),
        SC_COPY(40, 37),
        SC_SET(38, 0),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 39, 54),
        SC_COPY(24, 48),
        SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 24, 2),
        SC_CALCULATE(OPERAND_VALUE, SC_ADD, 39, 24),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_MOVE(OPERAND_VALUE, SC_BLOCK, 24, 38, 39, 40),
        SC_WAIT(OPERAND_NUMBER, 12),
        SC_MOVE(OPERAND_VALUE, SC_BLOCK, 24, 35, 36, 37),
        SC_UNLOAD_MODEL,
        SC_RETURN,
    },
};
