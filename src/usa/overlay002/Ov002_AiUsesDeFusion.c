#include "../game/ov002_ai.h"
#include "../game/ov002_list.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_fusion_recipe.h"
#include "../game/ov002_fusion_rules.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_summon_rules.h"

extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);

int Ov002_AiUsesDeFusion(Ov002Effect *effect) {
    int i;

    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (Ov002_CountMonsters(1 - effect->player) != 0) {
        return 0;
    }
    for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
        if (Ov002_EffectFitsSlot(effect, effect->player, i)) {
            if (Ov002_PassesRevivalMarkCheck(&SLOT(effect->player, i).card)) {
                Ov002Player *base = &DUEL.players[effect->player & 1];
                unsigned flags = base->slots[i].flags;

                /* Test SLOT_ATTACK_USED and SLOT_SECOND_ATTACK_USED separately. */
                if (((flags >> 22) & 1) + ((flags >> 23) & 1)) {
                    int id = base->slots[i].card.id;
                    int copy = COPY(base->slots[i].card);
                    int materialCount = Ov002_GetFusionMaterialCount(id);
                    int attack = Card_GetAttack(id);

                    if (attack >= Card_GetDefence(id)) {
                        if (Ov002_CountFreeMonsterZones(effect->player) + 1 >= materialCount) {
                            if (materialCount == Ov002_ListCards(effect->player, effect->id,
                                    copy)) {
                                if (Ov002_CheckFusionMaterialArray(id, materialCount, LIST_CARDS)) {
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}
