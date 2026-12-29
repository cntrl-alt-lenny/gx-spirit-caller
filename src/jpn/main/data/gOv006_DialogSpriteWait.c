#include "../../game/recipe_script_data.h"
#include "../../game/script_commands.h"

u32 gOv006_DialogSpriteWait[] = {
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gOv006_DialogSpriteUpdate),
};
