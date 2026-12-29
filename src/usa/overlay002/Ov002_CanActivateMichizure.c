#include "../game/ov002_battle.h"
#include "../game/card_text.h"
#include "../game/ov002_card_search.h"

int Ov002_CanActivateMichizure(Ov002Effect *effect) {
    if (effect->event == EVENT_DESTROYED || effect->event == EVENT_SLOT_DEPARTURE) {
        if (effect->departure.slot <= LAST_MONSTER_SLOT) {
            if (effect->departure.skipCheck == 0 && effect->departure.destination == GRAVE) {
                u32 location = Ov002_FindCard(effect->departure.copy);
                u16 place = (u16)location;
                int area = ((int)place >> 8) & 0xff;
                u16 index = (u16)(location >> 16);
                Ov002CardWord *card = Ov002_GetCardWord(location & 0xff, area, (int)index);
                if (card->player == effect->player) {
                    if (Card_IsMonster(card->id) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
