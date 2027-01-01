#include "game/ov002_turn.h"
#include "game/ov002_battle.h"
#include "game/ov002_chain.h"
#include "game/ov002_card_search.h"
#include "game/ov002_end_phase.h"
#include "game/ov002_events.h"
#include "game/ov002_prompt.h"
#include "game/ov002_queue.h"

#include "game/ov002_card_tables.h"

extern int Ov002_CheckPackedEffectActivation(u32 packed, u16 copy, int value);

/* Indices five to nine resume the corresponding effect after a prompt. */
int Ov002_EndPhaseCheckPlayerEffects(u32 turnPlayer) {
    u32 id;
    u32 packed;
    u32 i = DUEL.scanIndex;
    if (i < END_PHASE_PLAYER_EFFECTS) {
        /* Combining the two tests swaps registers. */
        if (i < END_PHASE_PLAYER_EFFECTS) {
            packed = ((turnPlayer << 31) & 0x80000000) |
                     ((EVENT_END_PHASE << 25) | 0x400000 | (NO_EFFECT_SLOT << 16));
            do {
                id = gOv002_EndPhasePlayerEffects[i].id;
                if (Ov002_CheckPackedEffectActivation(packed | (u16)id, 0, 0)) {
                    if (PLAYER_TYPE[turnPlayer] == 0 && gOv002_EndPhasePlayerEffects[i].askPlayer != 0) {
                        Ov002_AskYesNoAboutCard(250, Ov002_FindCopyByCardId(turnPlayer, id));
                    } else {
                        DUEL.dialogResult = 1;
                    }
                    DUEL.scanIndex += END_PHASE_PLAYER_EFFECTS;
                    return 0;
                }
                i = DUEL.scanIndex + 1;
                DUEL.scanIndex = i;
            } while (i < END_PHASE_PLAYER_EFFECTS);
        }
    } else {
        u32 index = i - END_PHASE_PLAYER_EFFECTS;
        if (DUEL.dialogResult) {
            Ov002_TryTriggerEffect(
                    ((turnPlayer << 31) & 0x80000000) |
                            ((EVENT_END_PHASE << 25) | 0x400000 | (NO_EFFECT_SLOT << 16)) |
                            (u16)gOv002_EndPhasePlayerEffects[index].id,
                    0, 0);
        } else {
            Ov002_QueueRemoveSlotEffect(
                    turnPlayer, PLAYER_EFFECTS, gOv002_EndPhasePlayerEffects[index].id, 0);
            DUEL.scanIndex++;
        }
        DUEL.scanIndex -= END_PHASE_PLAYER_EFFECTS;
        return DUEL.scanIndex >= END_PHASE_PLAYER_EFFECTS;
    }
    return 1;
}
