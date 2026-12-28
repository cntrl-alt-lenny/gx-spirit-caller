#include "game/script_commands.h"

extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[24];
} data_020d0e80 = {
    SCRIPT_BEGIN,
    {
        { data_020d0e80.commands0, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_LOAD_MODEL(OPERAND_NUMBER, 36, data_020dcfc0),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 18, 18, 18),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 2, 0),
        SC_WAIT(OPERAND_NUMBER, 30),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 40, 0),
        SC_WAIT(OPERAND_NUMBER, 26),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 96, 0),
        SC_SCALE(OPERAND_NUMBER, SC_ASYNC, 49, 21, 21, 21),
        SC_WAIT(OPERAND_NUMBER, 49),
        SC_UNLOAD_MODEL,
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
        0,
    },
};
