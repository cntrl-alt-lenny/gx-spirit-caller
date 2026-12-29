#include "../../game/picture_scripts.h"
#include "../../game/script_commands.h"

u32 gPackInfoModel0SelectMaterials[17] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 0, 0x40, 0, gPackInfoModel0SelectMaterials[7]),
    SC_ENABLE_MATERIALS(OPERAND_NUMBER, OPERAND_NUMBER, -1, 1),
    SC_JUMP(gPackInfoDetailBasePRetry),

    SC_ENABLE_MATERIALS(OPERAND_NUMBER, OPERAND_NUMBER, -1, 1),
    SC_ENABLE_MATERIALS(OPERAND_NUMBER, OPERAND_NUMBER, 0, 0),
    SC_ENABLE_MATERIALS(OPERAND_NUMBER, OPERAND_NUMBER, 1, 0),
    SC_ENABLE_MATERIALS(OPERAND_NUMBER, OPERAND_NUMBER, 3, 0),
    SC_JUMP(gPackInfoDetailBasePRetry),
};
