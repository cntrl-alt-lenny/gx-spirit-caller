#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

typedef struct {
    unsigned short id;
    unsigned short side:1, zone:5, tag:6, pad:2, flip:1, rest:1;
} Card;
typedef struct { int pad; int side; } Context;

extern Context data_ov002_022cd65c;

extern int Card_GetSpellSpeed(int id);
extern int Ov002_IsDamageStepReplyAllowed(int id, int event);
extern int func_ov002_021b4a84(int a);
int Ov002_IsActivationTimingAllowed(Card *self, Card *other) {
    int side = self->side ^ self->flip;
    if (other) {
        int value = Card_GetSpellSpeed(self->id);
        if (value < Card_GetSpellSpeed(other->id)) return 0;
        if (Card_GetSpellSpeed(self->id) < 2) return 0;
        if (self->zone >= 5 && self->zone <= FIELD_SLOT) {
            unsigned int flags = data_ov002_022cf08c.players[self->side & 1].slots[self->zone].flags;
            if (((flags >> 1) | (flags >> 2)) & 1) return 0;
        }
    } else {
        if (Card_GetSpellSpeed(self->id) < 2 && self->id != 0x131e && self->id != 0x14d7 && self->id != 0x154c) {
            if (self->tag > 5) {
                int valid = 0;
                if (self->zone <= 4) {
                    if (self->tag == 6 || (int)self->tag == 7 || self->tag == 8) valid = 1;
                }
                if (valid == 0) {
                if (side == data_ov002_022cd65c.side) data_ov002_022cf08c.unk1d80 = 0x16;
                return 0;
            }
            }
            if (!(data_ov002_022cf08c.turnPlayer == side && (data_ov002_022cf08c.phase == 2 || data_ov002_022cf08c.phase == 4))) {
                if (side == data_ov002_022cd65c.side) data_ov002_022cf08c.unk1d80 = 0x16;
                return 0;
            }
        }
    }
    if ((data_ov002_022cf08c.flags & 1) && Ov002_IsDamageStepReplyAllowed(self->id, self->tag) == 0) {
        if (side == data_ov002_022cd65c.side) data_ov002_022cf08c.unk1d80 = 0x15;
        return 0;
    }
    if ((self->tag == 0x1f || (int)self->tag == 0x20 || self->tag == 0x21) && other == 0) {
        if (func_ov002_021b4a84(self->id) == 0) return 0;
    }
    return 1;
}
