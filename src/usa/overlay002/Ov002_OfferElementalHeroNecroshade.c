#include "../game/ov002_summon.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_summon_materials.h"
#include "../game/ov002_summon_rules.h"

enum { NORMAL_SUMMON_MASK = 0x10, SET_MONSTER_MASK = 0x40 };

int Ov002_OfferElementalHeroNecroshade(void) {
    int actionMask;
    switch (SUMMON.phase) {
    case 0:
        actionMask = SUMMON.position ? SET_MONSTER_MASK : NORMAL_SUMMON_MASK;
        if ((actionMask & Ov002_GetNormalSummonOrSetMaskByMode(
                                  SUMMON.player, SUMMON.copy, 2, SUMMON.option)) > 0) {
            if ((actionMask & Ov002_GetNormalSummonOrSetMaskByMode(
                                      SUMMON.player, SUMMON.copy, 0, SUMMON.option)) > 0) {
                if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
                    DUEL.dialogResult = 1;
                } else {
                    Ov002_AskYesNoAboutCard(0x72, SUMMON.copy);
                }
            } else {
                DUEL.dialogResult = 1;
            }
        } else {
            DUEL.dialogResult = 0;
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    case 1:
        if (DUEL.dialogResult) {
            int graveCopy = 0;
            int i;
            SUMMON.count = 0;
            SUMMON.savedCard = ELEMENTAL_HERO_NECROSHADE;
            for (i = DUEL.players[SUMMON.player & 1].graveCount - 1; i >= 0; i--) {
                if (DUEL.players[SUMMON.player & 1].grave[i].id == ELEMENTAL_HERO_NECROSHADE) {
                    if (!Ov002_SlotHasEffectValue(SUMMON.player, PLAYER_EFFECTS,
                                ELEMENTAL_HERO_NECROSHADE,
                                COPY(DUEL.players[SUMMON.player & 1].grave[i]))) {
                        graveCopy = COPY(DUEL.players[SUMMON.player & 1].grave[i]);
                        break;
                    }
                }
            }
            Ov002_QueueCardActivation(SUMMON.player, GRAVE, graveCopy);
            Ov002_QueueAddPlayerEffect(SUMMON.player, ELEMENTAL_HERO_NECROSHADE, 5, (u16)graveCopy);
            return 1;
        }
        SUMMON.phase = 0;
        break;
    }
    return Ov002_ChooseSummonTributes();
}
