#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

u32 gStaffRollPairGamePicture0Commands[] = {
    SC_SET_MESH(OPERAND_NUMBER, 1, gStaffRollPairGameMeshes.entries),
    SC_FILE_PATH(OPERAND_VALUE, 34),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_STOP,
};
