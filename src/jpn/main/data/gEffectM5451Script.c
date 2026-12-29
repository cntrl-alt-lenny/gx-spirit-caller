#include "../../game/sprite_scripts.h"
#include "../../game/script_commands.h"

extern ScriptModelData gEffectModelData[];

SpriteScript_020d0e80 gEffectM5451Script = {
    SCRIPT_BEGIN,
    {
        { gEffectM5451Script.commands0, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_LOAD_MODEL(OPERAND_NUMBER, 151, gEffectModelData),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 8, 0),
        SC_ROTATE(OPERAND_NUMBER, SC_ASYNC, 180, 0, -8, 0),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 8, 8, 8),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 120),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 67, 0),
        SC_WAIT(OPERAND_NUMBER, 53),
        SC_UNLOAD_MODEL,
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
        0,
    },
};
