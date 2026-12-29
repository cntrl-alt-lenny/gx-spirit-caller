#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

u32 gCardInfoPictureModel0Commands[17] = {
    SC_LOAD_MODEL(OPERAND_NUMBER, 0, gDetailBaseModels.entries),
    SC_UNSCALED(OPERAND_NUMBER, 1),
    SC_FLAG5(OPERAND_NUMBER, 0),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 322, 328, -256),
    SC_ALPHA_SCALE(OPERAND_NUMBER, OPERAND_NUMBER, -1, 0),
    SC_ALPHA_SCALE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
    SC_ALPHA_SCALE(OPERAND_NUMBER, OPERAND_NUMBER, 1, 1),
    SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 23, 0, 0),
    SC_STOP,
};
