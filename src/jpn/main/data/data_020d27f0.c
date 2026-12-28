#include "../../game/script_commands.h"

extern u32 data_020d2880[];

struct {
    u32 begin;
    ScriptPart parts[1];
    u32 end;
} data_020d27f0 = {
    SCRIPT_BEGIN,
    {
        { data_020d2880, OBJECT_3D },
    },
    SCRIPT_END,
};
