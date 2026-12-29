#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

u32 gStaffRollLogoScrollCommands[] = {
    SC_BG_LAYER(OPERAND_NUMBER, 5),
    SC_BACKGROUND(OPERAND_NUMBER, 0, gStaffRollBackgrounds),
    SC_BG_PRIORITY(OPERAND_NUMBER, 3),
    SC_BG_POSITION(OPERAND_NUMBER, 0, 112),
    SC_BG_MOVE(OPERAND_NUMBER, SC_BLOCK, 224, 0, 0, 0),
    SC_STOP,
};
