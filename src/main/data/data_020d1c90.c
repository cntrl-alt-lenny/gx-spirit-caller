#include "game/script_commands.h"
#include "game/script_jumps.h"

extern unsigned char data_020d1d48[];
extern u32 data_020d1d7c[];

struct {
    u32 begin;
    ScriptPart parts[22];
    u32 end;
} data_020d1c90 = {
    SCRIPT_BEGIN,
    {
        { data_020d1d48, OBJECT_EFFECT },
        { data_020d1d7c, OBJECT_3D },
        { &data_020d1dd4, OBJECT_3D },
        { &data_020d1de0, OBJECT_3D },
        { &data_020d1dec, OBJECT_3D },
        { &data_020d1df8, OBJECT_3D },
        { &data_020d1e04, OBJECT_3D },
        { &data_020d1e10, OBJECT_3D },
        { &data_020d1e1c, OBJECT_3D },
        { &data_020d1e28, OBJECT_3D },
        { &data_020d1e34, OBJECT_3D },
        { &data_020d1e40, OBJECT_3D },
        { &data_020d1e4c, OBJECT_3D },
        { &data_020d1e58, OBJECT_3D },
        { &data_020d1e64, OBJECT_3D },
        { &data_020d1e70, OBJECT_3D },
        { &data_020d1e7c, OBJECT_3D },
        { &data_020d1e88, OBJECT_3D },
        { &data_020d1e94, OBJECT_3D },
        { &data_020d1ea0, OBJECT_3D },
        { &data_020d1eac, OBJECT_3D },
        { &data_020d1eb8, OBJECT_3D },
    },
    SCRIPT_END,
};
