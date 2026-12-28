#include "game/script_commands.h"

extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
    u32 commands0[16];
} data_020d1fe0 = {
    SCRIPT_BEGIN,
    {
        { data_020d1fe0.commands0, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_LOAD_MODEL(OPERAND_NUMBER, 65, data_020dcfc0),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 16, 16, 16),
        SC_SCALE(OPERAND_NUMBER, SC_ASYNC, 60, 24, 24, 24),
        SC_WAIT(OPERAND_NUMBER, 60),
        SC_UNLOAD_MODEL,
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
        0,
    },
};
