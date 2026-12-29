#include "../../game/list_scripts.h"
#include "../../game/script_commands.h"

u32 gOv006_CardInfoModel0SelectMaterials[13] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 0, 0x4, 0, gOv006_CardInfoModel0SelectMaterials[7]),
    SC_ENABLE_MATERIALS(OPERAND_NUMBER, OPERAND_NUMBER, -1, 1),
    SC_JUMP(gOv006_CardInfoModel0MaterialWait),

    SC_ENABLE_MATERIALS(OPERAND_NUMBER, OPERAND_NUMBER, -1, 0),
    SC_ENABLE_MATERIALS(OPERAND_NUMBER, OPERAND_NUMBER, 2, 1),
    SC_JUMP(gOv006_CardInfoModel0MaterialWait),
};
