#include "../../game/effect_scripts.h"
#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

u32 gEffectM5000FlaCommands[] = {
    SC_WAIT(OPERAND_NUMBER, 50),
    SC_LOAD_MODEL(OPERAND_NUMBER, 150, gEffectModelData),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 28, 0, 0, gEffectM5000FlaStop),
    SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 50, 0),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 96),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 16),
    SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
    SC_BILLBOARD(OPERAND_NUMBER, 1),
    SC_WAIT(OPERAND_NUMBER, 35),
    SC_UNLOAD_MODEL,
};
