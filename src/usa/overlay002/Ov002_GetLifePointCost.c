#include "game/ov002_decision_cards.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_field_counts.h"

extern u32 Card_GetType(int id);

/* Life Points the acting side pays to use the effect; for Wall of Revealing Light, the least that
 * can be paid. For some cards this depends on the effect's category or event. */
int Ov002_GetLifePointCost(Ov002Effect *effect) {
    int side = effect->player ^ effect->swapPlayer;
    int cost = 0;

    if (Card_GetType(effect->id) == CARD_TYPE_SPELL && effect->category == 0) {
        if (Ov002_CountActiveCardsOf(side, SPELL_ECONOMICS, -1) != 0) {
            return 0;
        }
    }
    if (effect->event == EVENT_USE_SPELL_TRAP_TABLE) {
        return 0;
    }
    switch (effect->id) {
    case BARK_OF_DARK_RULER:
        cost = 100;
        break;
    case ARCHFIEND_S_ROAR:
    case 0x1741:
    case 0x1775:
    case 0x17c9:
    case MIND_HAXORZ:
    case BATTERY_CHARGER:
    case WEED_OUT:
    case GOBLIN_OUT_OF_THE_FRYING_PAN:
    case MALFUNCTION:
    case COUNTER_CLEANER:
    case 0x1b57:
        cost = 500;
        break;
    case GEAR_GOLEM_THE_MOVING_FORTRESS:
    case BRAIN_CONTROL:
    case PREMATURE_BURIAL:
    case SASUKE_SAMURAI_2:
    case ENCHANTING_FITTING_ROOM:
    case FULFILLMENT_OF_THE_CONTRACT:
    case RE_FUSION:
        cost = 800;
        break;
    case 0x1138:
    case TOON_WORLD:
    case SEVEN_TOOLS_OF_THE_BANDIT:
    case CONFISCATION:
    case DELINQUENT_DUO:
    case SEAL_OF_THE_ANCIENTS:
    case 0x14b6:
    case 0x14c7:
    case EXCHANGE_OF_THE_SPIRIT:
    case HIEROGLYPH_LITHOGRAPH:
    case ROPE_OF_SPIRIT:
    case DIFFUSION_WAVE_MOTION:
    case MAGICAL_SCIENTIST:
    case SKILL_DRAIN:
    case CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END:
    case WALL_OF_REVEALING_LIGHT:
    case ABYSSAL_DESIGNATOR:
    case FOREST_GUARD_GREEN_BABOON:
    case SYSTEM_DOWN:
    case TRIAGE:
    case 0x1935:
    case DARK_DEAL:
    case RITUAL_FOREGONE:
    case INSTANT_FUSION:
        cost = 1000;
        break;
    case 0x14ab:
    case AUTONOMOUS_ACTION_UNIT:
    case MY_BODY_AS_A_SHIELD:
        cost = 1500;
        break;
    case INJECTION_FAIRY_LILY:
    case 0x156a:
    case FINAL_COUNTDOWN:
    case DIMENSION_FUSION:
    case DEMISE_KING_OF_ARMAGEDDON:
        cost = 2000;
        break;
    case CYBER_STEIN:
        cost = 5000;
        break;
    case DARK_MAGIC_CURTAIN:
    case SOLEMN_JUDGMENT:
    case JUDGMENT_OF_PHARAOH:
    case 0x17bc:
    case RETURN_FROM_THE_DIFFERENT_DIMENSION:
    case VANITY_S_CALL:
        cost = DUEL.players[side & 1].lifePoints >> 1;
        break;
    case 0x11cf:
        if (effect->event != EVENT_STANDBY) {
            cost = 500;
        }
        break;
    case 0x143e:
    case SENRI_EYE:
        if (effect->category != 0) {
            cost = 100;
        }
        break;
    case CARD_SHUFFLE:
    case RECYCLE:
    case SHIFTING_SHADOWS:
        if (effect->category != 0) {
            cost = 300;
        }
        break;
    case HORN_OF_LIGHT:
    case MALEVOLENT_NUZZLER:
    case ULTIMATE_OFFERING:
    case INSPECTION:
    case SOUL_DEMOLITION:
    case ARCHFIENDS_OATH:
        if (effect->category != 0) {
            cost = 500;
        }
        break;
    case ROYAL_OPPRESSION:
        if (effect->category != 0) {
            cost = 800;
        }
        break;
    case WEAPON_CHANGE:
        if (effect->category != 0) {
            cost = 700;
        }
        break;
    case REVIVAL_JAM:
        if (effect->event == EVENT_DESTROYED) {
            cost = 1000;
        }
        break;
    case 0x188f:
        if (effect->event == EVENT_DESTROYED) {
            cost = 500;
        }
        break;
    case 0x1445:
        if (effect->category == 0 && Ov002_CountCopyEffects(effect->copy, effect->id) < 3) {
            cost = DUEL.players[side & 1].lifePoints >> 1;
        }
        break;
    case 0x11a0:
        cost = 3000;
        break;
    }
    return cost;
}
