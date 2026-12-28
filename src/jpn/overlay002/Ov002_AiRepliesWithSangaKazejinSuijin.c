#include "../game/ov002_ai.h"

/* This test reads the event value at offset 0x14. */
typedef struct {
    u16 unusedId;
    u16 player : 1;
    u16 : 15;
    char pad4[0x10];
    u16 low, high;
} EffectValue;

int Ov002_AiRepliesWithSangaKazejinSuijin(EffectValue *effect) {
    int opponent = 1 - effect->player;
    int lifePoints = DUEL.players[opponent & 1].lifePoints;

    if ((int)effect->high >= lifePoints) {
        return 1;
    }
    return effect->low >= effect->high;
}
