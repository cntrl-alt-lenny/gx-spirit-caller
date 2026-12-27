#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct SelfDE04 { u16 f0; u16 side:1; u16 rest:15; char pad[8]; u16 fc; };
struct State { char pad[0x5b8]; int state; };
extern struct State data_ov002_022ce1a8;

extern int Ov002_CanRemoveFromGrave(int arg0, int arg1);
extern int Ov002_CountListableCards(int player, int card, int filter);
extern void Ov002_RequestCardListChoice(int player, int effectId, int value);
extern void Ov002_AddListTarget(struct SelfDE04 *self, int arg1, int arg2, int arg3);
int Ov002_ChooseSoulDemolition(struct SelfDE04 *self) {
    if (self->fc == 0) return 1;
    switch (data_ov002_022ce1a8.state) {
    case 0:
        if (Ov002_CanRemoveFromGrave(self->side, 1 - self->side) != 0 &&
            Ov002_CountListableCards(self->side, self->f0, 0) != 0) {
            Ov002_RequestCardListChoice(self->side, self->f0, 0);
            data_ov002_022ce1a8.state++;
            return 0;
        }
        data_ov002_022ce1a8.state += 2;
    case 2:
        if (Ov002_CanRemoveFromGrave(self->side, self->side) != 0 &&
            Ov002_CountListableCards(1 - self->side, self->f0, 0) != 0) {
            Ov002_RequestCardListChoice(1 - self->side, self->f0, 0);
            data_ov002_022ce1a8.state++;
            return 0;
        }
        data_ov002_022ce1a8.state += 2;
    case 4:
        return 1;
    case 1:
    case 3:
        Ov002_AddListTarget(self, data_ov002_022cf08c.replyValues[1] & 1, GRAVE,
                data_ov002_022cf08c.replyValues[1]);
        data_ov002_022ce1a8.state++;
        return 0;
    }
    return 0;
}
