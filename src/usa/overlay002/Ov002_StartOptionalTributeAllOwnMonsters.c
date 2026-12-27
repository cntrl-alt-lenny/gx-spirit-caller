#include "ov002_core.h"

struct SelfB5B4 {
    u16 f0;
    u16 b0 : 1;
    u16 pad : 15;
    u16 f4;
    u16 f6;
    u16 f8;
};

extern int Ov002_CanTributeAllOrUseCopyEffect(struct SelfB5B4 *self);
extern int Ov002_StartOptionalActivation(struct SelfB5B4 *effect, int previous);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_TributeOwnSlots(int b0, int mask);

int Ov002_StartOptionalTributeAllOwnMonsters(struct SelfB5B4 *self, int arg1) {
    int kind;
    int count;
    int i;

    if (Ov002_CanTributeAllOrUseCopyEffect(self) == 0) return -1;
    kind = Ov002_StartOptionalActivation(self, arg1);
    if (kind == 1) {
        count = 0;
        for (i = 0; i < 5; i++) {
            if (Ov002_GetSlotType(self->b0, i) == 0x11) count++;
        }
        Ov002_TributeOwnSlots(self->b0, 0x1f << (self->b0 << 4));
        self->f8 = count;
    }
    return kind;
}
