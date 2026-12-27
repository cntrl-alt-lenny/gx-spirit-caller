/* Ov002_ResolveKarmaCut: CE288->f_5a8 state-machine ticker (sibling of the
 * other ov002 tickers). Dispatches on state-125 via a dense jump table
 * (0..3 -> 125..128), no default catch beyond the table's own range
 * check. */
#include "ov002_core.h"

typedef unsigned short u16;

struct S022360ac {
    u16 f0;
    u16 b0 : 1;
    u16 _pad0 : 15;
    char _pad1[8];
    u16 fc;
};

extern int Ov002_FindLastInGraveById(int player, int arg1);
extern int Ov002_CanRemoveFromGrave(int arg0, int arg1);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);
extern int Ov002_RemoveSlotFromPlay(int a, int b, int c, int d);
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
extern int Ov002_IsTargetStillThere(void *self, int idx, int *out);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);

int Ov002_ResolveKarmaCut(struct S022360ac *self)
{
    int state = CE288->f_5a8;

    switch (state) {
    case 128: {
        int val, lo, hi;

        if (Ov002_IsTargetStillThere(self, 0, 0) == 0) {
            goto fail128;
        }

        val = Ov002_GetTargetSlot((struct node *)self, 0);
        lo = val & 0xff;
        hi = (((u16)val) >> 8) & 0xff;

        if (Ov002_EffectStillFitsSlot((int)self, lo, hi) == 0) {
            goto fail128;
        }
        if (Ov002_RemoveSlotFromPlay((int)self, lo, hi, 0) == 0) {
            goto fail128;
        }

        {
            struct Ov002Slot *slot = (struct Ov002Slot *)
                (data_ov002_022cf16c + (lo & 1) * 0x868 + hi * 20 + 0x30);
            self->fc = slot->id;
        }
        return 0x7f;
fail128:
        return 0;
    }
    case 127: {
        int bit0 = self->b0;
        int opp = 1 - bit0;

        if (Ov002_CanRemoveFromGrave(bit0, opp) == 0) {
            return 0;
        }
        func_ov002_021e2b3c();
        return 0x7e;
    }
    case 126: {
        int opp = 1 - self->b0;
        int idx = Ov002_FindLastInGraveById(opp, self->fc);

        if (idx < 0) {
            return 0x7d;
        }
        {
            int opp2 = 1 - self->b0;
            struct Ov002Slot *rec = (struct Ov002Slot *)
                (data_ov002_022cf16c + (opp2 & 1) * 0x868 + 0x418 + idx * 4);
            Ov002_QueueRemoveFromPlayByGraveCopy(opp2, rec, 1);
        }
        return 0x7e;
    }
    case 125:
        func_ov002_021e2c5c();
        return 0;
    default:
        return 0;
    }
}
