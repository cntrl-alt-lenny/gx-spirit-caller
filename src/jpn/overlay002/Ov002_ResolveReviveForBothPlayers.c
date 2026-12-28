#include "../game/ov002_summon.h"
#include "../game/ov002_effect_steps.h"

extern int Card_IsSpecialSummonOnly(int card);
extern int Ov002_CountSlotEffects(int player, int slot, int effectId);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern int Ov002_LacksPlayerEffect1A1B(int arg);
extern int Ov002_CanSpecialSummon(int player);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_StartSpecialSummon(int player, Ov002CardWord *card, int faceUp, int position,
        u32 sourceAndFlags);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp,
        int sourceAndFlags);

int Ov002_ResolveReviveForBothPlayers(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int player = (u8)Ov002_GetTargetSlot(effect, EFFECTS.targetIndex);
    int canSummon;
    int graveIndex;
    Ov002CardWord *card;

    if (effect->effectNegated) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        EFFECTS.targetIndex = 0;
        canSummon = Ov002_CanSpecialSummon(0);
        /* This step uses the die counter as a mask of players allowed to summon. */
        EFFECTS.dieAttempt = canSummon | (Ov002_CanSpecialSummon(1) << 1);
        Ov002_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        if (EFFECTS.targetIndex < effect->choiceCount && Ov002_CountFreeMonsterZones(player) != 0 &&
                ((EFFECTS.dieAttempt >> player) & 1)) {
            graveIndex = Ov002_FindInGrave(player,
                    Ov002_GetTargetCopy(effect, EFFECTS.targetIndex));
            if (graveIndex >= 0 && Ov002_CanSpecialSummonFromGrave(player, player, graveIndex) !=
                    0) {
                card = &DUEL.players[player & 1].grave[graveIndex];
                switch (effect->id) {
                case 0x133b:
                    if (card->id == effect->id) {
                        if (Ov002_CountSlotEffects(player, PLAYER_EFFECTS, effect->id) >= 10) {
                            break;
                        }
                        Ov002_AddPlayerEffect(player, effect->id, 1, 0);
                    }
                    Ov002_StartSpecialSummonAskPosition(player, card,
                            Card_IsSpecialSummonOnly(card->id) != 0,
                            effect->id << 16);
                    break;
                case THE_SHALLOW_GRAVE:
                    if (Ov002_LacksPlayerEffect1A1B(player) != 0) {
                        Ov002_StartSpecialSummon(player, card, 0, SUMMON_DEFENCE, effect->id << 16);
                    }
                    break;
                case THE_GRAVE_OF_ENKINDLING:
                    Ov002_StartSpecialSummon(player, card, 1, SUMMON_DEFENCE, effect->id << 16);
                    break;
                }
            }
        }
        return 0x7e;
    case 0x7e:
        EFFECTS.targetIndex++;
        return EFFECTS.targetIndex >= 2 ? 100 : 0x7f;
    case 100:
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
