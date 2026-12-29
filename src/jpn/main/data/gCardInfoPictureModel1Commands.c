#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern ScriptModelData gEffectModelData[];

u32 gCardInfoPictureModel1Commands[16] = {
    SC_LOAD_MODEL(OPERAND_NUMBER, 2, gEffectModelData),
    SC_UNSCALED(OPERAND_NUMBER, 1),
    SC_SET_POSITION(OPERAND_NUMBER, -2432, 96, -16),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 704, 704, 256),
    SC_DESCRIBE_TEXTURE(OPERAND_NUMBER, 8, gDuelEffectsMeshes.entries),
    SC_SET_TEXTURE(OPERAND_NUMBER, 1, 0x17000),
    SC_SET_PALETTE(OPERAND_NUMBER, 1, 0),
    SC_STOP,
};
