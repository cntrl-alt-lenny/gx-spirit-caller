#include "../game/ov002_ai.h"

extern int Card_IsLvMonster(int id);
extern int Card_ListNamedSummonTargets(int card, int *out);
extern int Ov002_FindInDeckById(int player, int id);
extern int Ov002_FindInHandById(int player, int cardId);

int Ov002_AiFindLevelUpCard(int player, int slotIndex) {
    int levels[2];
    int id = DUEL.players[player & 1].slots[slotIndex].card.id;
    int last;

    if (Card_IsLvMonster(id) != 0) {
        last = Card_ListNamedSummonTargets(id, levels) - 1;
        if (id < levels[last]) {
            if (Ov002_FindInHandById(player, levels[last]) >= 0 || Ov002_FindInDeckById(player,
                    levels[last]) >= 0) {
                return levels[last];
            }
        }
    }
    return 0;
}
