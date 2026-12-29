#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

u32 gEffectE0029ModelCommands16[] = {
    SC_SET(SCRIPT_SHARED_VALUES + 2, 15),
    SC_JUMP(gEffectE0029HonooSetupCommands),
};
