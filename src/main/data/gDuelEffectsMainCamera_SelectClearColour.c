#include "game/script_commands.h"

extern int gDuelEffectsMainCamera_ClearReturn;

u32 gDuelEffectsMainCamera_SelectClearColour[] = {
    SC_SET_CLEAR_COLOUR(OPERAND_NUMBER, 31, 0, 0, 0),
    SC_BRANCH(SC_BRANCH_JUMP, 6, 61),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[65]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[65]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[65]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[65]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[65]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[65]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[65]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[65]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[65]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[65]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[65]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[65]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[70]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[75]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[80]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[85]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[90]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[95]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[70]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[75]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[80]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[70]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[75]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[80]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[110]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[70]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[75]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[80]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[70]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[75]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[80]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[70]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[75]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[80]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[70]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[75]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[80]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[70]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[75]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[80]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[110]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[70]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[75]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[80]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[70]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[75]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[80]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[70]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[75]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[80]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[70]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[75]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[80]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[110]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[100]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[105]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[110]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[110]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[70]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[75]),
    SC_ADDRESS(gDuelEffectsMainCamera_SelectClearColour[80]),

    /* data_020e1788 */
    SC_SET_CLEAR_COLOUR(OPERAND_NUMBER, 31, 0, 0, 0),
    SC_JUMP(gDuelEffectsMainCamera_ClearReturn),

    /* data_020e179c */
    SC_SET_CLEAR_COLOUR(OPERAND_NUMBER, 31, 16, 23, 29),
    SC_JUMP(gDuelEffectsMainCamera_ClearReturn),

    /* data_020e17b0 */
    SC_SET_CLEAR_COLOUR(OPERAND_NUMBER, 31, 29, 16, 5),
    SC_JUMP(gDuelEffectsMainCamera_ClearReturn),

    /* data_020e17c4 */
    SC_SET_CLEAR_COLOUR(OPERAND_NUMBER, 31, 1, 2, 5),
    SC_JUMP(gDuelEffectsMainCamera_ClearReturn),

    /* data_020e17d8 */
    SC_SET_CLEAR_COLOUR(OPERAND_NUMBER, 31, 21, 19, 28),
    SC_JUMP(gDuelEffectsMainCamera_ClearReturn),

    /* data_020e17ec */
    SC_SET_CLEAR_COLOUR(OPERAND_NUMBER, 31, 29, 10, 2),
    SC_JUMP(gDuelEffectsMainCamera_ClearReturn),

    /* data_020e1800 */
    SC_SET_CLEAR_COLOUR(OPERAND_NUMBER, 31, 0, 0, 7),
    SC_JUMP(gDuelEffectsMainCamera_ClearReturn),

    /* data_020e1814 */
    SC_SET_CLEAR_COLOUR(OPERAND_NUMBER, 31, 31, 31, 31),
    SC_JUMP(gDuelEffectsMainCamera_ClearReturn),

    /* data_020e1828 */
    SC_SET_CLEAR_COLOUR(OPERAND_NUMBER, 31, 0, 0, 5),
    SC_JUMP(gDuelEffectsMainCamera_ClearReturn),

    /* data_020e183c */
    SC_SET_CLEAR_COLOUR(OPERAND_NUMBER, 31, 0, 0, 0),
    SC_JUMP(gDuelEffectsMainCamera_ClearReturn),
};
