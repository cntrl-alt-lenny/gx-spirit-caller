#include "ov002_core.h"

typedef unsigned short u16;
typedef struct {
    u16 f0;
    u16 _pad1 : 1;
    u16 kind : 5;
} SelfExt02205ca0;

extern int Ov002_CountActiveCards(int id);
struct Ov002Effect;
extern int Ov002_CanActivateUnionEquipOrSummon(void *effect, void *context);

int Ov002_CanActivateUnionOrMainPhaseOneOption(SelfExt02205ca0 *self, struct Ov002Effect *arg1) {
    if (self->kind >= 5 && D016C->f_cf8 == 2) {
        if (Ov002_CountActiveCards(0x13f2) == 0)
            return 2;
    }
    return Ov002_CanActivateUnionEquipOrSummon(self, arg1);
}
