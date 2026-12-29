#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_slot_stats.h"

extern unsigned int Card_GetLevel(int id);

int Ov002_AiUsesThePuppetMagicOfDarkRuler(Ov002Effect *effect) {
    int i;
    int level;

    if (Ov002_AiChooseOneListCard(effect->player, effect->id, 0) >= 0) {
        level = (int)Card_GetLevel(Ov002_GetChosenListCard()->id);
        for (i = 0; i < MONSTER_SLOTS; i++) {
            if (DUEL.players[effect->player & 1].slots[i].card.id) {
                if (Ov002_GetSlotLevel(effect->player, i) >= level) {
                    return 0;
                }
            }
        }
        return 1;
    }
    return 0;
}
