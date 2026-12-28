/* The script of the staff roll; Ov021_OpenStaffRoll starts it. Each pair is a list of commands and
 * the type of its object. */
#include "../../game/script_commands.h"

StaffRollScript gStaffRollScript = {
    {
        SCRIPT_BEGIN,
        {
            { gStaffRollEffectCommands, OBJECT_EFFECT },
            { gStaffRollBackgroundCommands, OBJECT_BACKGROUND },
        },
        SCRIPT_END,
    },
};
