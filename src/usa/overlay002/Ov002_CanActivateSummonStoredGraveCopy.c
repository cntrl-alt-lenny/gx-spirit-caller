#include "../game/ov002_field.h"
#include "../game/ov002_effect.h"
#include "../game/card_text.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_summon_rules.h"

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

