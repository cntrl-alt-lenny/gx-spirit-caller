#include "../../game/duel_scripts.h"
#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gDuelEffectsMainLightSet_State19[6] = {
    SC_LIGHT_DIRECTION(OPERAND_NUMBER, OPERAND_NUMBER, 0, 256, -256, -256),
    SC_LIGHT_COLOUR(OPERAND_NUMBER, OPERAND_NUMBER, 0, 31, 31, 31),
};

/* Continue with lights 1 to 3. */
u32 gDuelEffectsMainLightSet_State19Lights1To3[22] = {
    SC_LIGHT_DIRECTION(OPERAND_NUMBER, OPERAND_NUMBER, 1, -256, -256, -256),
    SC_LIGHT_COLOUR(OPERAND_NUMBER, OPERAND_NUMBER, 1, 31, 31, 31),
    SC_LIGHT_DIRECTION(OPERAND_NUMBER, OPERAND_NUMBER, 2, 16, -16, -256),
    SC_LIGHT_COLOUR(OPERAND_NUMBER, OPERAND_NUMBER, 2, 31, 31, 31),
    SC_LIGHT_DIRECTION(OPERAND_NUMBER, OPERAND_NUMBER, 3, -256, -256, 256),
    SC_LIGHT_COLOUR(OPERAND_NUMBER, OPERAND_NUMBER, 3, 31, 31, 31),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_NE, 2, 19),
    SC_JUMP(gDuelEffectsMainLightSet_Setup),
};
