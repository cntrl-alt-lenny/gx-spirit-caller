/* Ov002_AiRepliesWithTheEyeOfTruth: returns 1 iff `data_ov002_022cf08c.phase > 1` (unsigned). */
#include "../game/ov002_duel.h"

int Ov002_AiRepliesWithTheEyeOfTruth(void) {
    return data_ov002_022cf08c.phase > 1;
}
