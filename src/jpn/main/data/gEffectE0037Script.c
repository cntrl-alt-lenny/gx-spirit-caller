#include "../../game/script_assets.h"
#include "../../game/sprite_scripts.h"
#include "../../game/script_commands.h"

SpriteScript_E0017 gEffectE0037Script = {
    SCRIPT_BEGIN,
    {
        { gEffectE0037Script.commands0, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_LOAD_MODEL(OPERAND_NUMBER, 67, gEffectModelData),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 12, 0),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 16, 16, 16),
        SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
        SC_FADE(OPERAND_NUMBER, SC_ASYNC, 6, 31, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 108),
        SC_UNLOAD_MODEL,
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
        0, 0, 0, 0,
    },
};
