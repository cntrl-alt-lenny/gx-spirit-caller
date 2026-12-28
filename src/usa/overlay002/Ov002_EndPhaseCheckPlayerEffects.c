#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"

enum { EFFECT_COUNT = 5 };
extern struct {
    u32 id;
    int askPlayer;
} gOv002_EndPhasePlayerEffects[EFFECT_COUNT];

extern int Ov002_CheckPackedEffectActivation(u32 packed, u16 value, int extra);
extern int Ov002_FindCopyByCardId(int a, u32 b);
extern int Ov002_AskYesNoAboutCard(int question, int copy);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);

/* Indices five to nine resume the corresponding effect after a prompt. */
int Ov002_EndPhaseCheckPlayerEffects(u32 turnPlayer) {
    u32 id;
    u32 packed;
    u32 i = DUEL.scanIndex;
    if (i < EFFECT_COUNT) {
        /* Combining the two tests swaps registers. */
        if (i < EFFECT_COUNT) {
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
                    DUEL.scanIndex += EFFECT_COUNT;
                    return 0;
                }
                i = DUEL.scanIndex + 1;
                DUEL.scanIndex = i;
            } while (i < EFFECT_COUNT);
        }
    } else {
        u32 index = i - EFFECT_COUNT;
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
        DUEL.scanIndex -= EFFECT_COUNT;
        return DUEL.scanIndex >= EFFECT_COUNT;
    }
    return 1;
}
