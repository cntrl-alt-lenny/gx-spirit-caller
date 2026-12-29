#include "../../game/script_assets.h"
#include "../../game/sprite_scripts.h"
#include "../../game/script_commands.h"

SpriteScript_E0028 gEffectE0028Script = {
    SCRIPT_BEGIN,
    {
        { gEffectE0028Script.commands0, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_SET(24, 61),
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 0, 0, gEffectE0028Script.commands1),
        SC_SET(24, 62),
    },
    {
        SC_LOAD_MODEL(OPERAND_VALUE, 24, gEffectModelData),
        SC_SET_POSITION(OPERAND_NUMBER, 0, 96, 160),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 2, 2, 2),
        SC_BILLBOARD(OPERAND_NUMBER, 1),
        SC_WAIT(OPERAND_NUMBER, 150),
        SC_UNLOAD_MODEL,
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
        0, 0,
    },
};
