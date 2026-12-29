#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

u32 gBattleCutInModelCommands3[] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_EQ, 2, 2),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_EQ, 3, 1),
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_LOAD_MODEL(OPERAND_NUMBER, 5, gDuelModelData),
    SC_MOVE_TEXTURE(OPERAND_NUMBER, 0, 0, 0x0),
    SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
    SC_FADE(OPERAND_NUMBER, SC_BLOCK, 12, 31, 0, 0),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_EQ, 3, 5),
    SC_FADE(OPERAND_NUMBER, SC_BLOCK, 12, 0, 0, 0),
    SC_UNLOAD_MODEL,
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_NE, 2, 2),
    SC_STOP,
    0,
};
