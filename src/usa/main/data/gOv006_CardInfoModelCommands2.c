#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

u32 gOv006_CardInfoModelCommands2[21] = {
    SC_SET_MESH(OPERAND_NUMBER, 8, gDuelEffectsMeshes.entries),
    SC_FILE_PATH(OPERAND_VALUE, 34),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),

    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x200),
    SC_FILE_PATH(OPERAND_VALUE, 34),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xfdff),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gOv006_CardInfoModelCommands2[4]),
    SC_STOP,
    SC_SET_MESH(OPERAND_NUMBER, 9, gDuelEffectsMeshes.entries),
    SC_FILE_PATH(OPERAND_VALUE, 34),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_STOP,
    0, 0, 0, /* Unexplained trailing words. */
};
