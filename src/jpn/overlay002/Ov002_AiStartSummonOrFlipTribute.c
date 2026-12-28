#include "../game/ov002_ai.h"

extern int Ov002_CountsAsTwoTributes(int summoner, int id, int player, int slot);
extern int Ov002_IsNormalSummonAllowed(int player);
extern int Ov002_StartSelectedSummon(int normalOrSet, int special, int options);
extern void Ov002_StartFlipSummon(int player, int slot);
extern int Ov002_AiPickNextTribute(int player, int cardId, int mode, int chosenCount,
        unsigned short *chosen);
extern int Ov002_AiGetTributeCount(int player, int copy, int checkSet);
extern int Ov002_AiShouldFlipBeforeTribute(int player, int slotIndex);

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
