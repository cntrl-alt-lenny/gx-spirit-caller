#include "game/script_commands.h"
#include "game/script_jumps.h"

/* SET falls through into data_020fbfec at the next word. */
u32 data_020fbfe8[] = { SC_SET(SCRIPT_SHARED_VALUES + 1, 0) };
