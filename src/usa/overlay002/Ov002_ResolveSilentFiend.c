#include "../game/ov002_effect_steps.h"
#include "../game/ov002_summon.h"

extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummon(int player);
extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void Ov002_StartSpecialSummon(int player, Ov002CardWord *card, int faceUp, int position,
        u32 sourceAndFlags);

/* Special Summons the target from a Graveyard in Defense Position. */
int Ov002_ResolveSilentFiend(Ov002Effect *effect) {
    int location;
    u16 halfLocation;
    u8 gravePlayer, area;
    u16 graveIndex;

    if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
        return 0;
    }
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (effect->choiceCount == 1) {
        location = Ov002_FindCard(Ov002_GetTargetCopy(effect, 0));
        halfLocation = location;
        area = halfLocation >> 8;
        gravePlayer = location;
        graveIndex = (u32)location >> 16;
        if (area == GRAVE) {
            if (Ov002_CanSpecialSummonFromGrave(effect->player, gravePlayer, graveIndex) != 0) {
                Ov002CardWord *card;
                int offset = graveIndex * sizeof(Ov002CardWord);
                card = (Ov002CardWord *)((char *)DUEL.players[gravePlayer & 1].grave + offset);
                Ov002_StartSpecialSummon(effect->player, card, 1, SUMMON_DEFENCE,
                        (u32)effect->id << 16);
                return 0x7f;
            }
        }
    }
    return 0;
}
