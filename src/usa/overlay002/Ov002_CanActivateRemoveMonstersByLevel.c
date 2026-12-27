#include "game/ov002_areas.h"

/* Ov002_CanActivateRemoveMonstersByLevel (ov002): player=self->b0; guard via Ov002_CanRemoveFromGrave(player,
 * player); pick found = Ov002_SlotHasEffect(player,0xb,0x14a0)!=0 ? Ov002_CountMonsters(player)
 * : Ov002_CountMonstersInGrave(player); if found==0, go to tail. Else scan p=0..1, s=0..4:
 * two independent walking pointers per player row (stride 0x14, +0x30
 * apart - same shape as Ov002_AiSimulateAttackPositions): "row"(id, bitfield:13) and
 * "other"(f_0e at +0x38 rel. to itself = slot+8). If id && f_0e &&
 * cmp_val (=Ov002_GetSlotLevel(p,s)) and cmp_val<=found, return 2.
 * Tail: mode (2-bit field at offset 12 of self->f2) ==3 ? 0 : 3. */
typedef unsigned short u16;

typedef struct {
    u16 f0;
    u16 b0 : 1;
    u16 _pad1 : 11;
    u16 mode : 2;
    u16 _pad2 : 2;
} Self02203b8c;

struct Slot02203b8c { unsigned int id : 13; };

extern char data_ov002_022cf08c[];
extern int Ov002_CanRemoveFromGrave(int a, int b);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CountMonsters(int a);
extern int Ov002_CountMonstersInGrave(int player);
extern int Ov002_GetSlotLevel(int player, int slot);

int Ov002_CanActivateRemoveMonstersByLevel(Self02203b8c *self, int unused1)
{
    int found;
    int p, s;

    if (!Ov002_CanRemoveFromGrave(self->b0, self->b0))
        goto tail;

    if (Ov002_SlotHasEffect(self->b0, PLAYER_EFFECTS, 0x14a0) != 0)
        found = Ov002_CountMonsters(self->b0);
    else
        found = Ov002_CountMonstersInGrave(self->b0);

    if (found == 0)
        goto tail;

    for (p = 0; p < 2; p++) {
        char *row = data_ov002_022cf08c + (p & 1) * 0x868;
        struct Slot02203b8c *slot = (struct Slot02203b8c *)(row + 0x30);
        char *other = row;

        for (s = 0; s < 5; s++, slot = (struct Slot02203b8c *)((char *)slot + 0x14), other += 0x14) {
            int cmp_val = Ov002_GetSlotLevel(p, s);
            unsigned int id = slot->id;
            unsigned short f_0e;

            if (id != 0) {
                f_0e = *(unsigned short *)(other + 0x38);
                if (f_0e != 0 && cmp_val != 0) {
                    if (cmp_val <= found)
                        return 2;
                }
            }
        }
    }

tail:
    return (self->mode == 3) ? 0 : 3;
}
