#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

int Ov002_AiStartSummonOrFlipTribute(int player, int handIndex, int setMonster) {
    u16 tributes[4];
    int id, tributeCount, tribute, i, slot;

    id = DUEL.players[player & 1].hand[handIndex].id;
    tributeCount = Ov002_AiGetTributeCount(player, COPY(DUEL.players[player & 1].hand[handIndex]),
            setMonster);
    if (Ov002_IsNormalSummonAllowed(player) == 0) {
        setMonster = 1;
    }
    i = 0;
    while (i < tributeCount) {
        tribute = Ov002_AiPickNextTribute(player, id, 0, i, tributes);
        if (tribute == -1) {
            return -1;
        }
        if (player == (unsigned char)tribute) {
            slot = ((u16)tribute >> 8) & 0xff;
            if (Ov002_AiShouldFlipBeforeTribute(player, slot) != 0) {
                Ov002_StartFlipSummon(player, slot);
                return 0;
            }
        }
        if (Ov002_CountsAsTwoTributes(player, id, (unsigned char)tribute, ((u16)tribute >> 8) &
                0xff) != 0) {
            tributes[i++] = tribute;
        }
        tributes[i++] = tribute;
    }
    DUEL.selectionPlayer = player;
    DUEL.selectedPlayer = player;
    DUEL.selectedCopy = COPY(DUEL.players[player & 1].hand[handIndex]);
    Ov002_StartSelectedSummon(setMonster == 0, 0, 1);
    AI_STATE.predictionReady = 0;
    return 1;
}
