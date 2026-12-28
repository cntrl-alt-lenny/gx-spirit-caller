#include "../game/ov002_field.h"
#include "../game/ov002_effect.h"

enum { TYPE_BEAST = 11 };

extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_CanSlotGoToGrave(int player, int index);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_GoesToGrave(int copy);
extern u32 Card_GetType(int id);

int Ov002_CanActivateManticoreOfDarkness(Ov002Effect *effect) {
    int i;
    int type;

    if (!Ov002_CanSpecialSummon(effect->player)) {
        return 0;
    }
    if (Ov002_FindInGrave(effect->player, effect->copy) < 0) {
        return 0;
    }
    for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
        if (Ov002_CanSlotGoToGrave(effect->player, i)) {
            type = Ov002_GetSlotType(effect->player, i);
            switch (type) {
            case TYPE_BEAST:
            case 12:
            case 16:
                return 1;
            }
        }
    }
    i = 0;
    if (i < DUEL.players[effect->player & 1].handCount) {
        do {
            Ov002CardWord *card = &DUEL.players[effect->player & 1].hand[i];
            int id = card->id;

            if (Ov002_GoesToGrave(COPY_AT(card))) {
                type = Card_GetType(id);
                switch (type) {
                case TYPE_BEAST:
                case 12:
                case 16:
                    return 1;
                }
            }
        } while (++i < DUEL.players[effect->player & 1].handCount);
    }
    return 0;
}
