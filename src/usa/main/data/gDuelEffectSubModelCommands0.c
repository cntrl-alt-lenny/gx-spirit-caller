#include "../../game/script_commands.h"

extern ScriptMeshData data_020e5ad0[];
extern u32 data_020e5dc0[];

u32 gDuelEffectSubModelCommands0[10] = {
    SC_SET(32, 0),
    SC_SET(34, 46),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_SET_MESH(OPERAND_NUMBER, 0, data_020e5ad0),
    SC_CALL(data_020e5dc0),
    SC_JUMP(gDuelEffectSubModelCommands0),
};
