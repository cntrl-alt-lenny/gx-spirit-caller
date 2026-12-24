#include "../game/ov002_duel.h"

typedef struct { u16 id; u16 side:1, zone:5, tag:6, mode:2, flip:1, rest:1; char pad[16]; u32 value; } Card;
typedef struct { int pad; int side; } Context;
typedef struct { char pad[4]; int side; char pad2[24]; int zone; } Selection;
typedef struct { char pad[0x5d4]; u32 count; char pad2[4]; unsigned char tags[32]; u32 values[32]; } List;
extern Context data_ov002_022cd65c;
extern Selection gOv002_Battle;

extern List data_ov002_022ce1a8;

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_IsMonster(int x);
extern int func_0203141c(int x);
extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
extern int Ov002_SlotHasEffectValue(int arg0, int arg1, int arg2, int arg3);
extern int Ov002_IsCardActiveAt(int a0, int a1, int a2);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_HasSpellZoneForCard(int player, int arg1);
extern int func_ov002_021fc728(Card *self, Card *other);
extern int func_ov002_021fd180(Card *self, Card *other);
int func_ov002_021fc2f8(Card *self, Card *other) {
    int valid;
    unsigned int i;
    unsigned int zone;
    if (self->id == 0) return 0;
    if (self->side == data_ov002_022cd65c.side) data_ov002_022cf08c.unk1d80 = 4;
    self->mode = 0;
    if (self->flip) return 0;
    if (self->zone == 11) {
        if (Card_IsMonster(self->id)) {
            if (func_0203141c(self->id) == 0) return 0;
            if (self->id != 0xfee) self->mode = 2;
        } else if (Card_GetType(self->id) == 22) {
            if (Ov002_HasSpellZoneForCard(self->side, self->id) == 0) return 0;
            if (data_ov002_022cf08c.turnPlayer != self->side) return 0;
            if (Card_GetIcon(self->id) == 0) {
                if (data_ov002_022cf08c.phase != 2 && data_ov002_022cf08c.phase != 4) return 0;
            }
            if (Ov002_CountActiveCards(0x1390) != 0) return 0;
        } else {
            unsigned int j;
            valid = 0;
            if (Ov002_HasSpellZoneForCard(self->side, self->id) == 0) return 0;
            if (Ov002_SlotHasEffect(self->side, 11, 0x14a5)) valid = 1;
            if (Ov002_SlotHasEffect(self->side, 11, 0x198a)) {
                if (Ov002_SlotHasEffectValue(self->side, 11, 0x198a, 1) == 0) valid = 1;
            }
            if (gOv002_Battle.side == self->side) {
                for (j = 0; j < data_ov002_022ce1a8.count; j++) {
                    if (data_ov002_022ce1a8.tags[j] == 18) {
                        if (Ov002_IsCardActiveAt(gOv002_Battle.side, gOv002_Battle.zone, 0x18f5)) valid = 1;
                    }
                }
            }
            if (valid == 0) return 0;
        }
    } else {
        if (Card_IsMonster(self->id)) return 0;
        zone = self->zone;
        if (zone < 5) return 0;
        if (data_ov002_022cf08c.players[self->side & 1].slots[zone].active != 0) return 0;
        if ((data_ov002_022cf08c.players[self->side & 1].slots[zone].flags >> 20) & 1) {
            if (Card_GetType(self->id) == 23 && Ov002_CountActiveCardsOf(self->side, 0x146f, -1) == 0) {
                if (self->side == data_ov002_022cd65c.side) data_ov002_022cf08c.unk1d80 = 1;
                return 0;
            }
            if (Card_GetIcon(self->id) == 5) {
                if (self->side == data_ov002_022cd65c.side) data_ov002_022cf08c.unk1d80 = 1;
                return 0;
            }
        }
    }
    if (data_ov002_022ce1a8.count == 0) {
        if (func_ov002_021fc728(self, other) && func_ov002_021fd180(self, other)) return 1;
    } else {
        for (i = 0; i < data_ov002_022ce1a8.count; i++) {
            self->tag = data_ov002_022ce1a8.tags[i];
            self->value = data_ov002_022ce1a8.values[i];
            if (func_ov002_021fc728(self, other) && func_ov002_021fd180(self, other)) return 1;
        }
    }
    return 0;
}
