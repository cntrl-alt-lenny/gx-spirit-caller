#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct SelfDE04;
struct SelfDE04 {
    u16 f0;
    u16 side : 1;
    u16 rest : 15;
};
struct State { char pad[0x5b8]; int phase; };
extern struct State data_ov002_022ce1a8;

extern int Ov002_CountListableCards(int player, int card, int filter);
extern void Ov002_RequestCardListChoice(int player, int effectId, int value);
extern void Ov002_AddListTarget(struct SelfDE04 *self, int arg1, int arg2, int arg3);

int Ov002_ChooseGraveTargetByOtherPlayer(struct SelfDE04 *self) {
    unsigned side = self->side;
    switch (data_ov002_022ce1a8.phase) {
    case 0:
        if (Ov002_CountListableCards(side, self->f0, side) == 0) return -1;
        data_ov002_022ce1a8.phase++;
        return 0;
    case 1:
        Ov002_RequestCardListChoice(1 - side, self->f0, side);
        data_ov002_022ce1a8.phase++;
        return 0;
    case 2:
        Ov002_AddListTarget(self, side, GRAVE, data_ov002_022cf08c.replyValues[1]);
    }
    return 1;
}
