#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

u32 gCardTextViewModelCommands[] = {
    SC_LOAD_MODEL(OPERAND_NUMBER, 9, gDuelFieldAndCardModels.entries),
    SC_UNSCALED(OPERAND_NUMBER, 1),
    SC_FLAG5(OPERAND_NUMBER, 0),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 322, 328, -256),
    SC_ALPHA_SCALE(OPERAND_NUMBER, OPERAND_NUMBER, -1, 0),
    SC_ALPHA_SCALE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
    SC_ALPHA_SCALE(OPERAND_NUMBER, OPERAND_NUMBER, 1, 1),
    SC_ALPHA_SCALE(OPERAND_NUMBER, OPERAND_NUMBER, 3, 1),

    /* data_020ce2ec */
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 1, 0, gCardTextViewModelCommands[23]),
    SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 31, 0, 0),
    SC_JUMP(gCardTextViewModelCommands[28]),

    /* data_020ce30c */
    SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
    SC_JUMP(gCardTextViewModelCommands[28]),

    /* data_020ce320 */
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gCardTextViewModelCommands[15]),
    SC_STOP,
    0, 0, 0, 0,
};
