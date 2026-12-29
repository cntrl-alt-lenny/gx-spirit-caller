#include "game/sprite_scripts.h"
#include "game/script_commands.h"

extern unsigned char gEffectE0014Model0FinishCommands[];
extern u32 gEffectE0014ModelCommands1[];
extern u32 gEffectE0014ModelCommands2[];
extern u32 gEffectE0014ModelCommands3[];
extern u32 gEffectE0014ModelCommands4[];
extern u32 gEffectE0014ModelCommands5[];
extern u32 gEffectE0014ModelCommands6[];
extern u32 gEffectE0014ModelCommands7[];
extern u32 gEffectE0014ModelCommands8[];
extern u32 gEffectE0014ValueSelectCommands[];
extern ScriptModelData gEffectModelData[];

SpriteScript_020d0480 gEffectE0014Script = {
    SCRIPT_BEGIN,
    {
        { gEffectE0014Script.commands0, OBJECT_3D },
        { gEffectE0014ModelCommands1, OBJECT_3D },
        { gEffectE0014ModelCommands2, OBJECT_3D },
        { gEffectE0014ModelCommands3, OBJECT_3D },
        { gEffectE0014ModelCommands4, OBJECT_3D },
        { gEffectE0014ModelCommands5, OBJECT_3D },
        { gEffectE0014ModelCommands6, OBJECT_3D },
        { gEffectE0014ModelCommands7, OBJECT_3D },
        { gEffectE0014ModelCommands8, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_SET(48, 0),
        SC_CALL(gEffectE0014ValueSelectCommands),
        SC_SET(46, 29),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 0, 0, gEffectE0014Script.commands1),
        SC_SET(46, 31),
    },
    {
        SC_LOAD_MODEL(OPERAND_VALUE, 46, gEffectModelData),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 12),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 37, 8),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 48, 0, 0, gEffectE0014Model0FinishCommands),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 90),
        SC_UNLOAD_MODEL,
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
    },
};
