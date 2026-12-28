#include "game/script_commands.h"

extern unsigned char data_020d5324[];
extern u32 data_020d5350[];
extern u32 data_020d53fc[];
extern u32 data_020d54f8[];
extern u32 data_020d5680[];
extern u32 data_020d580c[];
extern u32 data_020d58d8[];
extern u32 data_020d59a8[];
extern u32 data_020d5a80[];
extern u32 data_020d5b5c[];
extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[9];
    u32 end;
    u32 commands0[11];
    u32 commands1[14];
} data_020d5270 = {
    SCRIPT_BEGIN,
    {
        { data_020d5270.commands0, OBJECT_3D },
        { data_020d5350, OBJECT_3D },
        { data_020d53fc, OBJECT_3D },
        { data_020d54f8, OBJECT_3D },
        { data_020d5680, OBJECT_3D },
        { data_020d580c, OBJECT_3D },
        { data_020d58d8, OBJECT_3D },
        { data_020d59a8, OBJECT_3D },
        { data_020d5a80, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_SET(48, 3),
        SC_CALL(data_020d5b5c),
        SC_SET(48, 0),
        SC_CALL(data_020d5b5c),
        SC_SET(46, 143),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 0, 0, data_020d5270.commands1),
        SC_SET(46, 140),
    },
    {
        SC_LOAD_MODEL(OPERAND_VALUE, 46, data_020dcfc0),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 11, 11, 11),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 41, 0, 0, data_020d5324),
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 64, 0),
    },
};
