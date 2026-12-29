#include "../../game/sprite_scripts.h"
#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern ScriptModelData gEffectModelData[];

SpriteScript_020e0d40 gEffectE0001CardMesh12And13Script = {
    SCRIPT_BEGIN,
    {
        { gEffectE0001CardMesh12And13Script.commands0, OBJECT_3D },
        { gEffectE0001CardMesh12And13Script.commands1, OBJECT_3D },
        { gEffectE0001CardMesh12And13Script.commands2, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 1, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 1, 1),
        SC_LOAD_MODEL(OPERAND_NUMBER, 2, gEffectModelData),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 40),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, -128, 0),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
        SC_HIDE_WHILE_BUSY(OPERAND_NUMBER, 1, 2),
        SC_SET_TEXTURE(OPERAND_NUMBER, 1, 0x14000),
        SC_SET_PALETTE(OPERAND_NUMBER, 1, 0xd600),
        SC_SET_TEXTURE(OPERAND_NUMBER, 0, 0x13000),
        SC_SET_PALETTE(OPERAND_NUMBER, 0, 0xc100),
        SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
        SC_FADE(OPERAND_NUMBER, SC_BLOCK, 12, 31, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 3),
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 24, 0, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 9),
        SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 31, 0, 0),
        SC_FADE(OPERAND_NUMBER, SC_BLOCK, 18, 0, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 6),
        SC_UNLOAD_MODEL,
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
    },
    {
        SC_SET_MESH(OPERAND_NUMBER, 12, gDuelEffectsMeshes.entries),
        SC_FILE_PATH(OPERAND_NUMBER, 61),
        SC_SHOW_MODEL(OPERAND_NUMBER, 0),
        SC_WAIT_LOAD,
        SC_UNLOAD_MODEL,
        SC_STOP,
    },
    {
        SC_SET_MESH(OPERAND_NUMBER, 13, gDuelEffectsMeshes.entries),
        SC_FILE_PATH(OPERAND_NUMBER, 62),
        SC_SHOW_MODEL(OPERAND_NUMBER, 0),
        SC_WAIT_LOAD,
        SC_UNLOAD_MODEL,
        SC_STOP,
        0, 0,
    },
};
