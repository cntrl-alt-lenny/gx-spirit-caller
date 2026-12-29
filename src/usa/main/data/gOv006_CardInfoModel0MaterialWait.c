#include "../../game/recipe_script_data.h"
#include "../../game/script_commands.h"

u32 gOv006_CardInfoModel0MaterialWait[] = {
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gOv006_CardInfoModel0SelectMaterials),
};
