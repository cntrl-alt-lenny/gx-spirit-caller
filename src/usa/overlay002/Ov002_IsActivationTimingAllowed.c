#include "../game/ov002_chain.h"
#include "../game/ov002_summon.h"

extern int Card_GetSpellSpeed(int id);
extern int Ov002_IsDamageStepReplyAllowed(int id, int event);
extern int Ov002_IsSummonResponseCard(int a);

/* May the effect start now? In reply to another effect its spell speed must be at least 2 and not
 * below that effect's. Otherwise a slow effect, three cards excepted, needs its player's main phase.
 * An event after EVENT_END_PHASE also stops it, unless that is a summon and the effect is in a monster
 * slot. */
int Ov002_IsActivationTimingAllowed(Ov002Effect *effect, Ov002Effect *previous) {
    int actingPlayer = effect->player ^ effect->swapPlayer;

    if (previous) {
        int speed = Card_GetSpellSpeed(effect->id);

        if (speed < Card_GetSpellSpeed(previous->id)) {
            return 0;
        }
        if (Card_GetSpellSpeed(effect->id) < 2) {
            return 0;
        }
        if (effect->slot >= FIRST_BACK_ROW && effect->slot <= FIELD_SLOT) {
            u32 flags = SLOT(effect->player, effect->slot).flags;

            if (((flags >> 1) | (flags >> 2)) & 1) {
                return 0;
            }
        }
    } else {
        if (Card_GetSpellSpeed(effect->id) < 2 && effect->id != CURSE_OF_FIEND &&
                effect->id != 0x14d7 && effect->id != 0x154c) {
            if (effect->event > EVENT_END_PHASE) {
                int summonedMonster = 0;

                if (effect->slot <= LAST_MONSTER_SLOT) {
                    if (effect->event == EVENT_NORMAL_SUMMON ||
                            (int)effect->event == EVENT_FLIP_SUMMON ||
                            effect->event == EVENT_SPECIAL_SUMMON) {
                        summonedMonster = 1;
                    }
                }
                if (summonedMonster == 0) {
                    if (actingPlayer == DUEL_INFO.localPlayer) {
                        DUEL.unk1d80 = 22;
                    }
                    return 0;
                }
            }
            if (!(DUEL.turnPlayer == actingPlayer &&
                    (DUEL.phase == MAIN_PHASE_1 || DUEL.phase == MAIN_PHASE_2))) {
                if (actingPlayer == DUEL_INFO.localPlayer) {
                    DUEL.unk1d80 = 22;
                }
                return 0;
            }
        }
    }
    if ((DUEL.flags & 1) && Ov002_IsDamageStepReplyAllowed(effect->id, effect->event) == 0) {
        if (actingPlayer == DUEL_INFO.localPlayer) {
            DUEL.unk1d80 = 21;
        }
        return 0;
    }
    if ((effect->event == RESPOND_NORMAL_SUMMON || (int)effect->event == RESPOND_FLIP_SUMMON ||
            effect->event == RESPOND_SPECIAL_SUMMON) && previous == 0) {
        if (Ov002_IsSummonResponseCard(effect->id) == 0) {
            return 0;
        }
    }
    return 1;
}
