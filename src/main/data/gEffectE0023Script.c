#include "game/sprite_scripts.h"
#include "game/script_commands.h"

extern unsigned char gEffectE0023EffectCommands[];
extern ScriptModelData gEffectModelData[];

SpriteScript_020d1200 gEffectE0023Script = {
    SCRIPT_BEGIN,
    {
        { gEffectE0023Script.commands0, OBJECT_3D },
        { gEffectE0023EffectCommands, OBJECT_EFFECT },
    },
    SCRIPT_END,
    {
        SC_LOAD_MODEL(OPERAND_NUMBER, 42, gEffectModelData),
        SC_SET_POSITION(OPERAND_NUMBER, 0, 0, 0),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 12, 12, 12),
        SC_WAIT(OPERAND_NUMBER, 300),
        SC_UNLOAD_MODEL,
        SC_STOP,
    },
};
