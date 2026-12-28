#include "../game/ov002_field.h"
#include "../game/ov002_effect.h"

extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect,
        Ov002Effect *unusedContext);
extern u32 Ov002_FindCard(u32 copy);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern int Card_IsMonster(int id);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern int Card_IsToon(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int Ov002_HasFaceUpToonWorld(int arg);

int Ov002_CanActivateReviveStoredMonster(Ov002Effect *effect, Ov002Effect *previous) {
    int copy;
    u32 location;
    int index, area, player;
    Ov002CardWord *entry;

    copy = Ov002_GetSlotEffectValue(effect->player, PLAYER_EFFECTS, 0x1415);
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) == 0) {
        return 0;
    }
    if (copy >= 0) {
        location = Ov002_FindCard(copy);
        index = (u16)(location >> 16);
        player = (u8)location;
        area = (u8)((u16)location >> 8);
        entry = Ov002_GetCardWord(player, area, index);
        if (area != GRAVE) {
            return 0;
        }
        if (Card_IsMonster(entry->id) != 0) {
            if (Ov002_CanSpecialSummonFromGrave(effect->player, player, index) != 0) {
                if (Card_IsToon(entry->id) == 0 ||
                        Card_IsSpecialSummonOnly(entry->id) == 0 ||
                        Ov002_HasFaceUpToonWorld(effect->player) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

