#include "../../game/script_commands.h"

extern u32 gDuelEffectsMainMeshDepthAndId[];
extern u32 gDuelEffectsMainMeshPosition[];
extern u32 gDuelEffectsMainMeshRotate[];
extern u32 gDuelEffectsMainMeshVerticesByZ[];
extern unsigned char gDuelEffectsMainMeshFade[];

u32 gDuelEffectsMainMeshFadeAndOrientCommands[] = {
    SC_SET(33, 0),
    SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_CALL(gDuelEffectsMainMeshFade),
    SC_CALL(gDuelEffectsMainMeshPosition),
    SC_CALL(gDuelEffectsMainMeshRotate),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, -2049),
    SC_CALCULATE(OPERAND_NUMBER, SC_OR, 33, 2048),
    SC_CALL(gDuelEffectsMainMeshVerticesByZ),
    SC_JUMP(gDuelEffectsMainMeshDepthAndId),
};
