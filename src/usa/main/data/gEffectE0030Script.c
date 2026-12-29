#include "../../game/script_assets.h"
#include "../../game/sprite_scripts.h"
#include "../../game/script_commands.h"

SpriteScript_E0008 gEffectE0030Script = {
    SCRIPT_BEGIN,
    {
        { gEffectE0030Script.commands0, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_LOAD_MODEL(OPERAND_NUMBER, 65, gEffectModelData),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 16, 16, 16),
        SC_SCALE(OPERAND_NUMBER, SC_ASYNC, 60, 24, 24, 24),
        SC_WAIT(OPERAND_NUMBER, 60),
        SC_UNLOAD_MODEL,
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
        0,
    },
};
