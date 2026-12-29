#include "../game/ov002_effect.h"
#include "../game/ov002_resolve_moves.h"

int Ov002_ResolveElementalHeroAirman(Ov002Effect *self, Ov002Effect *arg) {
    switch (self->targets[2]) {
    case 1:
        return Ov002_ResolveDestroyCountedTargets(self);
    case 2:
        return Ov002_ResolveAddDeckChoiceToHand(self, arg);
    }
    return 0;
}
