/* data_ov002_022c8ff0: the computer's tests before it uses a card in its own turn
 * (func_ov002_02297c80, the first of two tables). */
#include "game/ov002_card_tables.h"

extern CardFunction Ov002_AiUsesWildNaturesRelease;
extern CardFunction func_ov002_02291810;

const CardFunctionEntry data_ov002_022c8ff0[4] = {
    { 0x16ce, Ov002_AiUsesWildNaturesRelease },
    { 0x15f2, func_ov002_02291810 },
    { 0x14e3, func_ov002_02291810 },
    { 0x12bf, func_ov002_02291810 },
};
