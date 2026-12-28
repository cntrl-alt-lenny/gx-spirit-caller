#include "../game/ov002_battle.h"

extern u32 Ov002_FindCard(u32 copy);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern int Card_IsMonster(int id);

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
