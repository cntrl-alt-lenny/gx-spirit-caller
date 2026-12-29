#include "../../game/sprite_scripts.h"
#include "../../game/script_commands.h"

extern int gEffectM4998ModelStop;
extern u32 gEffectM4998FlaCommands[];
#include "../../game/script_fragments.h"
extern ScriptModelData gEffectModelData[];

SpriteScript_020d5f00 gEffectM4998Script = {
    SCRIPT_BEGIN,
    {
        { gEffectM4998Script.commands0, OBJECT_3D },
        { gEffectM4998FlaCommands, OBJECT_3D },
        { gEffectM4998EffectCommands, OBJECT_EFFECT },
    },
    SCRIPT_END,
    {
        SC_WAIT(OPERAND_NUMBER, 30),
        SC_LOAD_MODEL(OPERAND_NUMBER, 145, gEffectModelData),
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 28, 0, 0, gEffectM4998ModelStop),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 30, 0),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, -160),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 160),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 3, 3, 3),
        SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
        SC_FADE(OPERAND_NUMBER, SC_BLOCK, 10, 31, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 255),
        SC_UNLOAD_MODEL,
    },
};
