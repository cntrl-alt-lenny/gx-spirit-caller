#include "game/script_commands.h"

extern unsigned char data_020cfdc8[];
extern u32 data_020cfe04[];
extern u32 data_020cfee8[];
extern u32 data_020cffd8[];
extern u32 data_020d00ac[];
extern u32 data_020d018c[];
extern u32 data_020d0308[];
extern u32 data_020d0344[];
extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[7];
    u32 end;
    u32 commands0[8];
    u32 commands1[16];
    u32 commands2[6];
} data_020cfd10 = {
    SCRIPT_BEGIN,
    {
        { data_020cfd10.commands0, OBJECT_3D },
        { data_020cfe04, OBJECT_3D },
        { data_020cfee8, OBJECT_3D },
        { data_020cffd8, OBJECT_3D },
        { data_020d00ac, OBJECT_3D },
        { data_020d018c, OBJECT_3D },
        { data_020d0308, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_WAIT(OPERAND_NUMBER, 15),
        SC_CALL(data_020d0344),
        SC_SET(46, 28),
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 48, 4, 0, data_020cfd10.commands1),
        SC_SET(46, 64),
    },
    {
        SC_LOAD_MODEL(OPERAND_VALUE, 46, data_020dcfc0),
        SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 48, 1, 0, data_020cfd10.commands2),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 35, 24),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 58),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 8),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_JUMP(data_020cfdc8),
    },
    {
        SC_SET_POSITION(OPERAND_NUMBER, 28, 171, 226),
        SC_BILLBOARD(OPERAND_NUMBER, 1),
        SC_JUMP(data_020cfdc8),
    },
};
