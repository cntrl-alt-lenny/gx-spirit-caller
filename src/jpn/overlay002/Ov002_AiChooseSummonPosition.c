#include "../game/ov002_prediction.h"

int Ov002_AiChooseSummonPosition(int player, int cardId, int faceUp, int tributeCount,
        u16 *tributes, int specialSummon) {
    int stats[AI_STAT_WORDS];
    int position;

    AI_STATE.player = player;
    position = Ov002_AiGetCardPositionPreference(player, cardId, faceUp, specialSummon);
    if (position != AI_UNDECIDED) {
        return position;
    }
    Ov002_AiPredictSummonedStats(player, cardId, tributeCount, tributes, stats);
    position = Ov002_AiWeighBattlePosition(player, stats[AI_STAT_ATTACK], stats[AI_STAT_DEFENCE]);
    if (position != AI_UNDECIDED) {
        return position;
    }
    return stats[AI_STAT_ATTACK] <= stats[AI_STAT_DEFENCE];
}
