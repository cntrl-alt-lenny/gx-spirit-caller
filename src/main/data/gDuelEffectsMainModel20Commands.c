#include "game/script_assets.h"
#include "game/script_commands.h"

extern u32 data_020e4248[];

u32 gDuelEffectsMainModel20Commands[] = {
    SC_SET(32, 0),
    SC_SET(34, 20),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 1),
    SC_SET_MESH_AT(OPERAND_NUMBER, 1, data_020cdd30.entries, 0x34400, 0x0),
    SC_CALL(data_020e4248),
    SC_UNLOAD_MODEL,
    SC_JUMP(gDuelEffectsMainModel20Commands),
};
