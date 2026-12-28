#include "../game/ov002_field.h"
#include "../game/ov002_effect.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect,
        Ov002Effect *unusedContext);
extern u32 Ov002_FindCard(u32 copy);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern int Card_IsMonster(int id);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);

int Ov002_CanActivateSummonStoredGraveCopy(Ov002Effect *effect, Ov002Effect *previous) {
    u32 location;
    u16 place;
    int area;
    int index;
    int player;
    Ov002CardWord *card;

    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) == 0) {
        return 0;
    }
    location = Ov002_FindCard(effect->value);
    place = (u16)location;
    index = (u16)(location >> 16);
    area = (place >> 8) & 0xff;
    player = location & 0xff;
    card = Ov002_GetCardWord(player, area, index);
    if (area != GRAVE) {
        return 0;
    }
    if (Card_IsMonster(card->id) != 0) {
        if (Ov002_CanSpecialSummonFromGrave(effect->player, player, index) != 0) {
            return 1;
        }
    }
    return 0;
}

