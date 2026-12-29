#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern u32 gBattleCutInCardSetupCommands[];
extern int gBattleCutInStopCommands;

u32 gBattleCutInModelCommands1[] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_EQ, 2, 2),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 18, 1, 0, gBattleCutInModelCommands1[8]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 19, 1, 0, gBattleCutInStopCommands),

    /* data_020cd4ac */
    SC_SET_MESH(OPERAND_NUMBER, 9, gDuelEffectsMeshes.entries),
    SC_FILE_PATH(OPERAND_NUMBER, 57),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_UNLOAD_MODEL,
    SC_SET(50, 80),
    SC_SET(51, 0),
    SC_SET(52, -16),
    SC_SET(41, -64),
    SC_CALL(gBattleCutInCardSetupCommands),
    SC_SET_TEXTURE(OPERAND_NUMBER, 1, 0x16000),
    SC_SET_PALETTE(OPERAND_NUMBER, 1, 0x1500),
    SC_SET_TEXTURE(OPERAND_NUMBER, 0, 0x16000),
    SC_SET_PALETTE(OPERAND_NUMBER, 0, 0x1500),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_EQ, 3, 3),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 18, 4, 0, gBattleCutInModelCommands1[43]),
    SC_WAIT(OPERAND_NUMBER, 22),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 19, 1, 0, gBattleCutInModelCommands1[38]),
    SC_WAIT(OPERAND_NUMBER, 15),

    /* data_020cd524 */
    SC_SHAKE(OPERAND_NUMBER, SC_ASYNC, 15, 8, 8, 0),
    SC_JUMP(gBattleCutInModelCommands1[43]),

    /* data_020cd538 */
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_EQ, 3, 4),
    SC_MOVE(OPERAND_VALUE, SC_ASYNC, 21, 50, 51, 52),
    SC_ROTATE(OPERAND_VALUE, SC_ASYNC, 21, 48, 41, 48),
    SC_WAIT(OPERAND_NUMBER, 21),
    SC_UNLOAD_MODEL,
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_NE, 2, 2),
    SC_JUMP(gBattleCutInStopCommands),
};
