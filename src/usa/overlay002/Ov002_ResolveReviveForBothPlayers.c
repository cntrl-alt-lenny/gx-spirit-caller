#include "../game/ov002_effect_steps.h"

extern int Card_IsSpecialSummonOnly(int card);
extern int Ov002_CountSlotEffects(int player, int slot, int effectId);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_CountFreeMonsterZones(int);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);
extern int Ov002_LacksPlayerEffect1A1B(int);
extern int Ov002_CanSpecialSummon(int);
extern void Ov002_AddPlayerEffect(int player, int, int, int);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern void func_ov002_0227ab74(int player, Ov002CardWord *card, int faceUp, int position,
        u32 sourceAndFlags);
extern void func_ov002_0227acc8(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);

int Ov002_ResolveReviveForBothPlayers(Ov002Effect *effect, int unusedPrevious) {
    int player = (u8)Ov002_GetTargetSlot(effect, EFFECTS.targetIndex);
    int idx;
    Ov002CardWord *card;

    if (effect->effectNegated) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        EFFECTS.targetIndex = 0;
        idx = Ov002_CanSpecialSummon(0);
        /* This step uses the die counter as a mask of players allowed to summon. */
        EFFECTS.dieAttempt = idx | (Ov002_CanSpecialSummon(1) << 1);
        func_ov002_021e2a4c();
        return 0x7f;
    case 0x7f:
        if (EFFECTS.targetIndex < effect->unk7 && Ov002_CountFreeMonsterZones(player) != 0 &&
                ((EFFECTS.dieAttempt >> player) & 1)) {
            idx = Ov002_FindInGrave(player, Ov002_GetTargetCopy(effect, EFFECTS.targetIndex));
            if (idx >= 0 && func_ov002_021c3304(player, player, idx) != 0) {
                card = &DUEL.players[player & 1].grave[idx];
                switch (effect->id) {
                case 0x133b:
                    if (card->id == effect->id) {
                        if (Ov002_CountSlotEffects(player, PLAYER_EFFECTS, effect->id) >= 10) {
                            break;
                        }
                        Ov002_AddPlayerEffect(player, effect->id, 1, 0);
                    }
                    func_ov002_0227acc8(player, card, Card_IsSpecialSummonOnly(card->id) != 0,
                            effect->id << 16);
                    break;
                case THE_SHALLOW_GRAVE:
                    if (Ov002_LacksPlayerEffect1A1B(player) != 0) {
                        func_ov002_0227ab74(player, card, 0, 1, effect->id << 16);
                    }
                    break;
                case THE_GRAVE_OF_ENKINDLING:
                    func_ov002_0227ab74(player, card, 1, 1, effect->id << 16);
                    break;
                }
            }
        }
        return 0x7e;
    case 0x7e:
        EFFECTS.targetIndex++;
        return EFFECTS.targetIndex >= 2 ? 100 : 0x7f;
    case 100:
        func_ov002_021e2b6c();
        return 0;
    }
    return 0;
}
