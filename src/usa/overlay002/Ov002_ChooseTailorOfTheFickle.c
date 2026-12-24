#include "../game/ov002_duel.h"

struct Self { u16 id; u16 player:1; u16 rest:15; };
struct node;
struct Target;
struct State { char pad[0x5b8]; int state; };
extern struct State data_ov002_022ce1a8;
extern int data_ov002_022cd664[];

extern int Card_GetName(int a0);
extern void func_ov002_021ae320(int a, int b);
extern void Ov002_AddTarget(struct Target *self, int side, int slot);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int func_ov002_02241008(void *self, int a1, int a2);
extern int Ov002_EffectFitsSlot(int a0, int a1, int a2);
extern int Ov002_CountFittingSlots(void *self);
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern void Ov002_StartSlotSelection(int arg0, int arg1, int arg2);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_FormatText(char *out, int fmt, int arg);
int Ov002_ChooseTailorOfTheFickle(struct Self *self) {
    char buf[0x100];
    int side, slot, i;
    int packed; int low, high; u16 v16;
    switch (data_ov002_022ce1a8.state) {
    case 0:
        if (!Ov002_CountFittingSlots(self)) return 1;
        func_ov002_021ae320(self->player, 0x8b);
        Ov002_StartSlotSelection(self->player, self->id, (int)Ov002_EffectFitsSlot);
        data_ov002_022ce1a8.state++;
        return 0;
    case 2:
        if (!Ov002_CountSlotsWhere(self, func_ov002_02241008)) return 1;
        if (data_ov002_022cd664[self->player] == 1) {
            side = (unsigned char)Ov002_GetTargetSlot((struct node *)self, 0) ^ 1;
            for (i = 0; i < 2; i++, side ^= 1) {
                for (slot = 0; slot <= 4; slot++) {
                    if (func_ov002_02241008(self, side, slot)) {
                        Ov002_AddTarget((struct Target *)self, side, slot);
                        return 1;
                    }
                }
            }
            return 1;
        } else {
            packed = Ov002_GetTargetSlot((struct node *)self, 0);
            low = (unsigned char)packed;
            v16 = (u16)packed;
            high = (v16 >> 8) & 0xff;
            Ov002_FormatText(buf, 0x8c, Card_GetName(data_ov002_022cf08c.players[low & 1].slots[high].card.id));
            func_ov002_021ae320(self->player, (int)buf);
            Ov002_StartSlotSelection(self->player, self->id, (int)func_ov002_02241008);
            data_ov002_022ce1a8.state++;
            return 0;
        }
    case 1:
    case 3:
        if (Ov002_IsTargetPicked()) {
            Ov002_AddTarget((struct Target *)self, data_ov002_022cf08c.selectedPlayer, data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
            data_ov002_022ce1a8.state++;
            return 0;
        } else {
            data_ov002_022ce1a8.state--;
            return 0;
        }
        return 0;
    default: return 1;
    }
}
