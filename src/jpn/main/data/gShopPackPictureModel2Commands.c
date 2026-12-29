#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

u32 gShopPackPictureModel2Commands[13] = {
    SC_SET_MESH(OPERAND_NUMBER, 0, gPackMeshes.entries),
    SC_FILE_PATH(OPERAND_VALUE, 34),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),

    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x40),
    SC_FILE_PATH(OPERAND_VALUE, 34),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xffbf),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gShopPackPictureModel2Commands[4]),
    SC_STOP,
};
