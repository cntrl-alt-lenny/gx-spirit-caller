#include "../game/ov002_chain.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_leave_field.h"

extern char gOv002_BattleSides_CardCopy[]; /* packed of the first battle card */

/* Event 22 names the copy of one battle card. Requests destruction of the other battle card, if
 * Ov002_FindCard finds it in a monster slot. */
int Ov002_ResolveDestroyBattlePartner(Ov002Effect *effect) {
    int packedLocation;
    int player;
    unsigned int slot;

    if (effect->event == EVENT_DESTROYED) {
        {
            int other;
            int copy;
            if (BATTLE.sides[0].packed == effect->departure.copy) {
                other = 1;
            } else {
                other = 0;
            }
            copy = BATTLE.sides[other].packed;
            packedLocation = Ov002_FindCard(copy);
        }
        player = packedLocation;
        {
            unsigned short location = (unsigned short)packedLocation;
            slot = (unsigned char)(location >> 8);
        }
        if (slot <= LAST_MONSTER_SLOT) {
            Ov002_DestroySlot(effect, (unsigned char)player, slot);
        }
    }
    return 0;
}
