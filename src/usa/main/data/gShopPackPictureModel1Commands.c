#include "../../game/script_assets.h"
#include "../../game/script_commands.h"


u32 gShopPackPictureModel1Commands[16] = {
    SC_LOAD_MODEL(OPERAND_NUMBER, 0, data_020f82c0.entries),
    SC_UNSCALED(OPERAND_NUMBER, 1),
    SC_SET_POSITION(OPERAND_NUMBER, -2432, -144, -16),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 704, 704, 704),
    SC_DESCRIBE_TEXTURE(OPERAND_NUMBER, 0, data_020f7f00.entries),
    SC_SET_TEXTURE(OPERAND_NUMBER, 0, 0x17000),
    SC_SET_PALETTE(OPERAND_NUMBER, 0, 0),
    SC_STOP,
};
