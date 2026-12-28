#include "game/script_commands.h"

extern unsigned char data_020d1244[];
extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[2];
    u32 end;
    u32 commands0[11];
} data_020d1200 = {
    SCRIPT_BEGIN,
    {
        { data_020d1200.commands0, OBJECT_3D },
        { data_020d1244, OBJECT_EFFECT },
    },
    SCRIPT_END,
    {
        SC_LOAD_MODEL(OPERAND_NUMBER, 42, data_020dcfc0),
        SC_SET_POSITION(OPERAND_NUMBER, 0, 0, 0),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 12, 12, 12),
        SC_WAIT(OPERAND_NUMBER, 300),
        SC_UNLOAD_MODEL,
        SC_STOP,
    },
};
