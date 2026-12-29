#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_card_search.h"

extern int Card_IsLvMonster(int id);
extern int Card_ListNamedSummonTargets(int card, int *out);

int Ov002_AiFindLevelUpCard(int player, int slotIndex) {
    int levels[2];
    int id = DUEL.players[player & 1].slots[slotIndex].card.id;
    int last;

    if (Card_IsLvMonster(id) != 0) {
        last = Card_ListNamedSummonTargets(id, levels) - 1;
        if (id < levels[last]) {
            if (Ov002_FindInHandByName(player, levels[last]) >= 0 || Ov002_FindInDeckByName(player,
                    levels[last]) >= 0) {
                return levels[last];
            }
        }
    }
    return 0;
}
