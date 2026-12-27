#include "../game/ov002_duel.h"

typedef struct {
    u16 id;
    u16 side:1, zone:5, tag:6, mode:2, flip:1, rest:1;
    char pad[16];
    unsigned int value;
} Card;
typedef struct { int pad; int side; } Context;
typedef struct { char pad[0x5d4]; unsigned int count; char pad2[4]; unsigned char tags[32]; unsigned int values[32]; } List;
extern Context data_ov002_022cd65c;

extern List data_ov002_022ce1a8;
extern int Card_IsMonster(int id);
extern int Card_IsUnion(int id);
extern int func_02031538(int x);
extern int Ov002_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);
extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_HasPlayerStartedEffect(u16 id);
extern int Ov002_IsActivationTimingAllowed(Card *self, Card *other);
extern int Ov002_CheckEffectActivation(Card *self, Card *other);
int Ov002_CanUseFaceUpEffect(Card *self, Card *other) {
    unsigned int i;
    int pair;
    int side = self->side ^ self->flip;
    if (side == data_ov002_022cd65c.side) data_ov002_022cf08c.unk1d80 = 4;
    if (self->id == 0) return 0;
    self->mode = 3;
    if (data_ov002_022cf08c.players[self->side & 1].slots[self->zone].active == 0) return 0;
    if (Ov002_HasPlayerStartedEffect(self->id) == 0) return 0;
    if (self->flip) {
        if (func_02031538(self->id) == 0) return 0;
    }
    if (Card_IsMonster(self->id)) {
        if (self->zone >= 5) {
            if (Card_IsUnion(self->id) == 0) return 0;
            pair = Ov002_GetEquippedSlot(self->side, self->zone);
            if (pair == 0xffff) return 0;
            if (Ov002_GetSlotLinkKind((unsigned char)pair, (unsigned char)(pair >> 8), self->side, self->zone) != 11) return 0;
        }
    } else {
        if (self->zone < 5) return 0;
    }
    if (data_ov002_022ce1a8.count == 0) {
        if (Ov002_IsActivationTimingAllowed(self, other) && Ov002_CheckEffectActivation(self, other)) return 1;
    } else {
        for (i = 0; i < data_ov002_022ce1a8.count; i++) {
            self->tag = data_ov002_022ce1a8.tags[i];
            self->value = data_ov002_022ce1a8.values[i];
            if (Ov002_IsActivationTimingAllowed(self, other) && Ov002_CheckEffectActivation(self, other)) return 1;
        }
    }
    return 0;
}
