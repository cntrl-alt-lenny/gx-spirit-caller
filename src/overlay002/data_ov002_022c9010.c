/* data_ov002_022c9010: the computer's tests before it uses a card in its own turn
 * (func_ov002_02297c80, the second of two tables). */
#include "game/ov002_card_tables.h"

extern CardFunction func_ov002_0229110c;
extern CardFunction Ov002_AiUsesBeastSoulSwap;
extern CardFunction Ov002_AiUsesSpiritualEarthArtKurogane;
extern CardFunction Ov002_AiUsesDeFusion;

const CardFunctionEntry data_ov002_022c9010[5] = {
    { 0x15e4, func_ov002_0229110c },
    { 0x192f, func_ov002_0229110c },
    { 0x13fe, Ov002_AiUsesDeFusion },
    { 0x1889, Ov002_AiUsesBeastSoulSwap },
    { 0x1927, Ov002_AiUsesSpiritualEarthArtKurogane },
};
