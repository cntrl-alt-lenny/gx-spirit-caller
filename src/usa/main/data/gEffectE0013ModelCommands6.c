#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern int gEffectE0013Model6StopCommands;
extern u32 gEffectE0013ValueSplitCommands[];

u32 gEffectE0013ModelCommands6[] = {
    SC_CALL(gEffectE0013ValueSplitCommands),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 48, 2, 0, gEffectE0013Model6StopCommands),
    SC_JUMP(gEffectE0013ModelCommands6[7]),

    /* data_020d0244 */
    SC_SET_MESH(OPERAND_NUMBER, 8, gDuelEffectsMeshes.entries),
    SC_FILE_PATH(OPERAND_NUMBER, 58),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_UNLOAD_MODEL,
    SC_STOP,
};
