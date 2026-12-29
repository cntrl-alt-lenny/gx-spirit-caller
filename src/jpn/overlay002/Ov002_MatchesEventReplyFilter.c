#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/card_text.h"
#include "../game/ov002_events.h"

extern int Card_HasHandActivation(int x);

int Ov002_MatchesEventReplyFilter(int side, int card) {
    u32 i;

    for (i = 0; i < EFFECTS.eventCount; i++) {
        switch (EFFECTS.events[i]) {
        case EVENT_DRAW:
            return PLAYER_TYPE[side] == COMPUTER_PLAYER;
        case EVENT_STANDBY:
            switch (card) {
            case CURSE_OF_FIEND:
            case NON_AGGRESSION_AREA:
            case THUNDER_OF_RULER:
            case ROYAL_WRIT_OF_TAXATION:
                return 1;
            }
            break;
        case EVENT_TO_BATTLE:
            switch (card) {
            case THE_REGULATION_OF_TRIBE:
            case EMBODIMENT_OF_APOPHIS:
            case A_FEINT_PLAN:
            case TAUNT:
            case THREATENING_ROAR:
            case 0x1aca:
                return 1;
            }
            break;
        case EVENT_TO_END:
            switch (card) {
            case EMBODIMENT_OF_APOPHIS:
            case 0x1aca:
                return 1;
            }
            break;
        case 6:
            switch (card) {
            case HOUSE_OF_ADHESIVE_TAPE:
            case EATGABOON:
            case CHAIN_DESTRUCTION:
            case TRAP_HOLE:
            case TORRENTIAL_TRIBUTE:
            case BOTTOMLESS_TRAP_HOLE:
            case HIDDEN_SOLDIERS:
            case 0x15c6:
            case PINEAPPLE_BLAST:
            case ADHESION_TRAP_HOLE:
            case CHAIN_DISAPPEARANCE:
                return 1;
            }
            if (Card_IsMonster(card) != 0 && Card_HasHandActivation(card) == 0) {
                return 1;
            }
            break;
        case 7:
            switch (card) {
            case HOUSE_OF_ADHESIVE_TAPE:
            case EATGABOON:
            case CHAIN_DESTRUCTION:
            case TRAP_HOLE:
            case TORRENTIAL_TRIBUTE:
            case BOTTOMLESS_TRAP_HOLE:
            case HIDDEN_SOLDIERS:
            case 0x15c6:
            case ADHESION_TRAP_HOLE:
            case CHAIN_DISAPPEARANCE:
                return 1;
            }
            if (Card_IsMonster(card) != 0) {
                return 1;
            }
            break;
        case 8:
            switch (card) {
            case CHAIN_DESTRUCTION:
            case TORRENTIAL_TRIBUTE:
            case SHADOW_OF_EYES:
            case BOTTOMLESS_TRAP_HOLE:
            case ADHESION_TRAP_HOLE:
            case CHAIN_DISAPPEARANCE:
            case MISPOLYMERIZATION:
            case TOKEN_FEASTEVIL:
            case D_D_TRAP_HOLE:
            case CHTHONIAN_POLYMER:
            case INFERNO_RECKLESS_SUMMON:
            case HUNTING_INSTINCT:
                return 1;
            }
            if (Card_IsMonster(card) != 0) {
                return 1;
            }
            break;
        case 11:
            switch (card) {
            case TRAGEDY:
                return 1;
            }
            break;
        case 9:
            switch (card) {
            case SHADOW_OF_EYES:
            case D_D_TRAP_HOLE:
                return 1;
            }
            break;
        case 16:
            switch (card) {
            case NUMINOUS_HEALER:
            case ATTACK_AND_RECEIVE:
                return 1;
            }
            break;
        case EVENT_ATTACK:
        case EVENT_REPLY:
            return 1;
        case 24:
            switch (card) {
            case ARMORED_GLASS:
                return 1;
            }
            break;
        case 25:
            switch (card) {
            case APPROPRIATE:
            case DROP_OFF:
                return 1;
            }
            break;
        case 27:
            switch (card) {
            case MICHIZURE:
            case GUST:
            case DRIVING_SNOW:
            case MAJOR_RIOT:
            case ROPE_OF_SPIRIT:
            case CHTHONIAN_BLAST:
            case D_TIME:
            case DESTINY_MIRAGE:
            case SEISMIC_SHOCKWAVE:
                return 1;
            }
            break;
        case 29:
            switch (card) {
            case FORCED_REQUISITION:
                return 1;
            }
            break;
        case EVENT_END_PHASE:
            if (PLAYER_TYPE[side] == COMPUTER_PLAYER) {
                return 1;
            }
            switch (card) {
            case VOLCANIC_ERUPTION:
            case RETURN_SOUL:
                return 1;
            }
            return side != DUEL.turnPlayer;
        case EVENT_END_BATTLE:
            if (side != DUEL.turnPlayer && card == ULTIMATE_OFFERING) {
                return 1;
            }
            break;
        case 31:
        case 32:
        case 33:
            return 1;
        case EVENT_CALCULATE_DAMAGE:
        case EVENT_BEFORE_DAMAGE:
        case EVENT_DAMAGE:
        case EVENT_BEFORE_CALCULATION:
        case EVENT_AFTER_DAMAGE:
        case EVENT_DESTROYED:
            return 1;
        }
    }
    return 0;
}
