#include "game/script_commands.h"

extern unsigned char data_020d0544[];
extern u32 data_020d055c[];
extern u32 data_020d05ec[];
extern u32 data_020d06dc[];
extern u32 data_020d0844[];
extern u32 data_020d09b0[];
extern u32 data_020d0a7c[];
extern u32 data_020d0b4c[];
extern u32 data_020d0c24[];
extern u32 data_020d0d00[];
extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[9];
    u32 end;
    u32 commands0[8];
    u32 commands1[21];
} data_020d0480 = {
    SCRIPT_BEGIN,
    {
        { data_020d0480.commands0, OBJECT_3D },
        { data_020d055c, OBJECT_3D },
        { data_020d05ec, OBJECT_3D },
        { data_020d06dc, OBJECT_3D },
        { data_020d0844, OBJECT_3D },
        { data_020d09b0, OBJECT_3D },
        { data_020d0a7c, OBJECT_3D },
        { data_020d0b4c, OBJECT_3D },
        { data_020d0c24, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_SET(48, 0),
        SC_CALL(data_020d0d00),
        SC_SET(46, 29),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 0, 0, data_020d0480.commands1),
        SC_SET(46, 31),
    },
    {
        SC_LOAD_MODEL(OPERAND_VALUE, 46, data_020dcfc0),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 12),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 8),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 48, 0, 0, data_020d0544),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 90),
        SC_UNLOAD_MODEL,
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
    },
};
