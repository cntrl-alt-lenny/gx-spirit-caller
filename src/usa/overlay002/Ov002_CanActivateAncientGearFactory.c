#include "../game/ov002_duel.h"

struct Self0220c0b8 {
    unsigned short id;
    unsigned short side : 1;
    unsigned short rest : 15;
};

extern int Ov002_CanRemoveFromGrave(int arg0, int arg1);
extern int Ov002_CountListableCards(int player, int card, int filter);

int Ov002_CanActivateAncientGearFactory(struct Self0220c0b8 *self) {
    int i;
    if (Ov002_CanRemoveFromGrave(self->side, self->side) == 0)
        return 0;
    i = 0;
    if (i < data_ov002_022cf08c.players[self->side & 1].handCount) {
        do {
            if (Ov002_CountListableCards(self->side, self->id, i) != 0)
                return 1;
            i++;
        } while (i < data_ov002_022cf08c.players[self->side & 1].handCount);
    }
    return 0;
}
