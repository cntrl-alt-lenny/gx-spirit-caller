#include "../game/ov002_summon.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_events.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_resolve_summon.h"
#include "../game/ov002_summon_rules.h"

int Ov002_ResolveSummonCopiesAfterLifeChange(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        switch (effect->id) {
        case GIANT_GERM:
            Ov002_DealEffectDamage(effect, 1 - effect->player, 500);
            break;
        case NIMBLE_MOMONGA:
            Ov002_QueueGainLifePoints(effect->player, 1000);
            break;
        }
        return 0x7f;
    case 0x7f:
        EFFECTS.targetIndex = 0;
        if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
            return 0;
        }
        if (Ov002_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (effect->id == NIMBLE_MOMONGA || effect->id == 0x136a) {
            if (Ov002_LacksSetBlockingPlayerEffect(effect->player) == 0) {
                return 0;
            }
        }
        if (Ov002_ListCards(effect->player, effect->id, 0) == 0) {
            return 0;
        }
    case 0x7e:
        if (Ov002_CountFreeMonsterZones(effect->player) == 0 || Ov002_ListCards(effect->player,
                effect->id, 0) == 0) {
            return 0x64;
        }
        if (effect->id == 0x136a && EFFECTS.targetIndex != 0) {
            return 0x64;
        }
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            DUEL.dialogResult = 1;
        } else {
            switch (effect->id) {
            case GIANT_GERM:
                Ov002_AskYesNoAboutCard(MSG_ASK_SUMMON_NAMED, effect->copy);
                break;
            case NIMBLE_MOMONGA:
            case 0x136a:
                Ov002_AskYesNoAboutCard(MSG_ASK_SET, effect->copy);
                break;
            }
        }
        return 0x7d;
    case 0x7d:
        if (DUEL.dialogResult == 0) {
            return 0x64;
        }
        if (EFFECTS.targetIndex++== 0) {
            Ov002_BeginEventGroup();
        }
        switch (effect->id) {
        case GIANT_GERM: {
            int side = effect->player;
            int index = Ov002_FindInDeckByName(side, effect->id);
            Ov002_StartSpecialSummon(side, &DUEL.players[side & 1].deck[index], 1, SUMMON_ATTACK,
                    0);
            break;
        }
        case NIMBLE_MOMONGA:
        case 0x136a: {
            int side = effect->player;
            int index = Ov002_FindInDeckByName(side, effect->id);
            Ov002_StartSpecialSummon(side, &DUEL.players[side & 1].deck[index], 0, SUMMON_DEFENCE,
                    0);
            break;
        }
        }
        return 0x7e;
    case 0x64:
        Ov002_QueueDeckShuffle(effect->player);
        if (EFFECTS.targetIndex != 0) {
            Ov002_EndEventGroup();
        }
        return 0;
    default:
        return 0;
    }
}
