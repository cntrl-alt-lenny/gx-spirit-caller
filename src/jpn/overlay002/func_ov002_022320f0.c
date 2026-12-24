#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 index:5; u16 rest:10; u16 pad4:6; u16 card:9; u16 pad5:1; u16 pad6; u16 masks[2]; u16 count; };
struct State { char pad[0x5a8]; int state; int remaining; };
extern struct State data_ov002_022ce1a8;

extern int Card_IsElementalHero(int id);
extern int Card_IsElementalOrDestinyHero(void *self);
extern int Ov002_CountFaceUpMonstersWhere(int player, int (*fn)(int));
extern int func_ov002_021b414c(int arg0, int arg1);
extern int Ov002_CountFaceUpSlotMatches(int self, int arg2);
extern int Ov002_CountFittingSlots(void *self);
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern int func_ov002_021e7494(void *arg0, int arg1, int arg2);
extern void Ov002_StartSlotSelection(int arg0, int arg1, int arg2);
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_021d864c(int arg0, int arg1);
extern int Ov002_DestroySlots(int a, int b);
extern void func_ov002_0229ce00(char *dst, const char *fmt, int val);
extern void func_ov002_021ae320(int a, int b);
int func_ov002_022320f0(struct Self *self) {
    char buffer[256];
    int count, mode, id;
    id = self->id;
    count = 0;
    mode = 1;
    int n;
    switch (id) {
    case 0x18e0: count = self->count; break;
    case 0x1a11: count = Ov002_CountFaceUpMonstersWhere(self->side, Card_IsElementalHero); break;
    case 0x1a28: count = func_ov002_021b414c(self->card, id); mode = 0; break;
    case 0x1a9f:
        count = Ov002_CountFaceUpSlotMatches(0, id);
        count += Ov002_CountFaceUpSlotMatches(1, id);
        break;
    case 0x1a80: {
        int index, offset;
        int side;
        n = Ov002_CountFaceUpMonstersWhere(self->side, (int (*)(int))Card_IsElementalOrDestinyHero);
        side = self->side;
        offset = 0x868 * (side & 1);
        index = self->index * 20;
        count = n;
        if (data_ov002_022cf08c.players[self->side & 1].slots[self->index].card.index * 2 + data_ov002_022cf08c.players[self->side & 1].slots[self->index].card.player == self->card) {
            if (data_ov002_022cf08c.players[self->side & 1].slots[self->index].active) count--;
        }
        mode = 0;
        break;
    }
    }
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        self->masks[1] = 0;
        self->masks[0] = 0;
        if (count <= 0) return 0;
        data_ov002_022ce1a8.remaining = count;
        n = Ov002_CountFittingSlots(self);
        if (n == 0) return 0;
        if (mode && n < data_ov002_022ce1a8.remaining) return 0;
        if (mode) {
            func_ov002_0229ce00(buffer, (const char *)0x71, data_ov002_022ce1a8.remaining);
            func_ov002_021ae320(self->side, (int)buffer);
        } else {
            func_ov002_021ae320(self->side, 0x119);
        }
        return 0x7f;
    case 0x7f:
        if (Ov002_CountSlotsWhere(self, func_ov002_021e7494) == 0) return 0x7c;
        Ov002_StartSlotSelection(self->side, self->id, (int)func_ov002_021e7494);
        return 0x7d;
    case 0x7d:
        if (Ov002_IsTargetPicked()) {
            int side = data_ov002_022cf08c.selectedPlayer;
            int bit = data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex;
            self->masks[side] |= 1 << bit;
            func_ov002_021d864c(side, bit);
            if (--data_ov002_022ce1a8.remaining) return 0x7f;
            return 0x7c;
        }
        if (!mode && count != data_ov002_022ce1a8.remaining) return 0x7c;
        return 0x7f;
    case 0x7c:
        Ov002_DestroySlots((int)self, self->masks[0] | self->masks[1] << 16);
        return 0;
    }
    return 0;
}
