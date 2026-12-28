#include "../game/ov002_chain.h"

extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern int Ov002_CanSpecialSummon(int player);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card,
        int faceUp, int sourceAndFlags);

int Ov002_ResolveReviveStoredCopy(Ov002Effect *effect) {
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
        return 0;
    }
    if (effect->choiceCount == 1) {
        u32 location = Ov002_FindCard(effect->targets[0]);
        u8 gravePlayer = location;
        u8 area = (u16)location >> 8;
        u16 graveIndex = location >> 16;
        if (area == GRAVE) {
            if (Ov002_CanSpecialSummonFromGrave(effect->player, gravePlayer, graveIndex) != 0) {
                /* Keep the Graveyard offset after the player stride for this address. */
                Ov002_StartSpecialSummonAskPosition(effect->player,
                        (Ov002CardWord *)((gravePlayer & 1) * (int)sizeof(Ov002Player) +
                                (char *)&DUEL + 0x418 + (graveIndex << 2)), 1, 0);
            }
        }
    }
    return 0;
}
