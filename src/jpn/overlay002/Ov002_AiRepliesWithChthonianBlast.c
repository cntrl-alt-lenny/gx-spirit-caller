#include "../game/ov002_ai.h"

extern int Ov002_FindExtremeMonsterStat(Ov002Effect *, unsigned short *out);
extern int Ov002_IsSlotUnaffectedByEffect(Ov002Effect *, int lo, int hi);

int Ov002_AiRepliesWithChthonianBlast(Ov002Effect *effect) {
    unsigned short target;
    int value;
    int player;
    int halfValue;

    value = Ov002_FindExtremeMonsterStat(effect, &target);
    if (Ov002_IsSlotUnaffectedByEffect(effect, target & 0xff, (target >> 8) & 0xff) != 0) {
        return 0;
    }
    player = effect->player;
    halfValue = value / 2;
    if (DUEL.players[player & 1].lifePoints <= halfValue) {
        return 0;
    }
    if (DUEL.players[(1 - player) & 1].lifePoints <= halfValue) {
        return 1;
    }
    return ((target & 0xff) == (1 - player)) ? 1 : 0;
}
