#include "../../game/script_tables.h"
#include "../../game/script_commands.h"

u32 gListPageBackgroundBase8[] = {
    SC_SET(44, 8),
    SC_JUMP(gListPageApplyBackground),
};
