#include "game/script_commands.h"

extern int data_020d6208;
extern u32 data_020d620c[];
extern unsigned char data_020d6264[];
extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[3];
    u32 end;
    u32 commands0[26];
} data_020d6180 = {
    SCRIPT_BEGIN,
    {
        { data_020d6180.commands0, OBJECT_3D },
        { data_020d620c, OBJECT_3D },
        { data_020d6264, OBJECT_EFFECT },
    },
    SCRIPT_END,
    {
        SC_WAIT(OPERAND_NUMBER, 30),
        SC_LOAD_MODEL(OPERAND_NUMBER, 149, data_020dcfc0),
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 28, 0, 0, data_020d6208),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 30, 0),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, -160),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 160),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 3, 3, 3),
        SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
        SC_FADE(OPERAND_NUMBER, SC_BLOCK, 10, 31, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 255),
        SC_UNLOAD_MODEL,
    },
};
